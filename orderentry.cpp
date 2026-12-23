#include <arpa/inet.h>
#include <atomic>
#include <cerrno>
#include <cstdio>
#include <cstring>
#include <functional>
#include <iostream>
#include <mutex>
#include <netinet/in.h>
#include <sys/epoll.h>
#include <sys/socket.h>
#include <thread>
#include <unistd.h>
#include <utility>
#include <vector>
/*




 */

class ServerOrderEntry {

public:
  ServerOrderEntry(int port, int queueBacklogsize, int MAX_EVENTS) {
    this->queueBacklogsize = queueBacklogsize;
    this->port = port;
    serverAddress.sin_family = AF_INET;
    serverAddress.sin_port = htons(port);
    serverAddress.sin_addr.s_addr = INADDR_ANY;
    this->MAX_EVENTS = MAX_EVENTS;
  }

  int start() {
    fd = socket(AF_INET, SOCK_STREAM | SOCK_NONBLOCK, 0);
    closeServer = false;
    if (fd < 0) {
      std::perror("socket issue");
      return -1;
    }

    int opt = 1;
    if (setsockopt(fd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt)) < 0) {
      std::perror("setsockopt issue");
      close(fd);
      return -1;
    }
    // what is setsockopt

    if (bind(fd, (struct sockaddr *)&serverAddress, sizeof(serverAddress)) <
        0) {
      std::perror("bind issue");
      close(fd);
      return -1;
    }

    if (listen(fd, queueBacklogsize) < 0) {
      std::perror("listen issue");
      close(fd);
      return -1;
    }

    epfd = epoll_create1(0);
    if (epfd < 0) {
      close(fd);
      std::perror("epoll create issue");
      return -1;
    }

    epoll_event ev{};
    ev.events = EPOLLIN;
    ev.data.fd = fd;
    if (epoll_ctl(epfd, EPOLL_CTL_ADD, fd, &ev) < 0) {
      std::perror("epoll_ctl: server fd");
      close(epfd);
      close(fd);
      return -1;
    }

    run();

    return 1;
  }

  void run() {
    std::vector<epoll_event> events(MAX_EVENTS);

    std::cout << "Listening on port: " << port << "...\n";
    while (!closeServer) {
      int n = epoll_wait(epfd, events.data(), MAX_EVENTS, -1);
      if (n < 0) {
        if (errno == EINTR)
          continue;
        std::perror("epoll_wait issue");
        break;
      }

      for (int i = 0; i < n; i++) {
        int f = events[i].data.fd;
        if (f == fd) {
          if (on_accept() == -1)
            continue;
        } else {
          if (on_readable(f) == -1)
            continue;
        }
      }
    }
  }

  int on_readable(int client_fd) {
    char buffer[1024] = {0};
    ssize_t bytes = recv(client_fd, buffer, sizeof(buffer) - 1, 0);

    if (bytes < 0) {
      if (errno == EAGAIN || errno == EWOULDBLOCK)
        return 0;
      std::perror("recv");
      close(client_fd);
      return -1;
    }

    if (bytes == 0) {
      close(client_fd);
      return -1;
    }

    buffer[bytes] = '\0';
    std::cout << "Message from the client: " << buffer << '\n';
    return 1;
  }

  int on_accept() {
    int client_fd = accept4(fd, nullptr, nullptr, SOCK_NONBLOCK);
    if (client_fd < 0) {
      if (errno == EAGAIN || errno == EWOULDBLOCK)
        return 0;
      std::perror("accept");
      return -1;
    }

    epoll_event client_ev{};
    client_ev.events = EPOLLIN;
    client_ev.data.fd = client_fd;
    if (epoll_ctl(epfd, EPOLL_CTL_ADD, client_fd, &client_ev) < 0) {
      std::perror("epoll_ctl and client_fd");
      close(client_fd);
      return -1;
    }
    return 1;
  }
  // so we can do a timeout on a seperate thread so
  int close_server() {
    if (fd != -1) {
      close(fd);
      close(epfd);
      closeServer = true;
      fd = -1;
      epfd = -1;
      return 1;
    }
    return -1;
  }

  // the destructors
  ~ServerOrderEntry() { close_server(); }

  // the no copying

  ServerOrderEntry(const ServerOrderEntry &) = delete;
  ServerOrderEntry &operator=(const ServerOrderEntry &) = delete;

  // the move constructor
  ServerOrderEntry(ServerOrderEntry &&other) noexcept
      : fd(std::exchange(other.fd, -1)), epfd(std::exchange(other.epfd, -1)),
        serverAddress(other.serverAddress),
        closeServer(other.closeServer.load()) {
    other.closeServer.store(true);
  }
  // the move assignment operator
  ServerOrderEntry &operator=(ServerOrderEntry &&other) noexcept {
    if (this != &other) {
      close_server();
      fd = std::exchange(other.fd, -1);
      epfd = std::exchange(other.epfd, -1);
      serverAddress = other.serverAddress;
      closeServer.store(other.closeServer.load());
      other.closeServer.store(true);
    }
    return *this;
  }

private:
  int fd = -1;
  int epfd = -1;
  int port;
  int queueBacklogsize;
  sockaddr_in serverAddress{};
  std::atomic<bool> closeServer{false};
  int MAX_EVENTS;
};

/*

demo zone
ok the next thing we want too work on is designing the message protocol
so


the message protocol is what?

so protocol could be

binary based protocol

simple binary encoding


message header,

fixed root block,




*/

int main() {
  ServerOrderEntry server(5555, 128, 128);
  server.start();
}
