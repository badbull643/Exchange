#include <arpa/inet.h>
#include <cstring>
#include <functional>
#include <iostream>
#include <mutex>
#include <netinet/in.h>
#include <sys/epoll.h>
#include <sys/socket.h>
#include <thread>
#include <unistd.h>
// create the tcp structure so

/*

so we want a file descriptor obkect


*/

class ServerOrderEntry {

public:
  ServerOrderEntry(int port, int queueBacklogsize, long long MAX_EVENTS) {
    this->queueBacklogsize = queueBacklogsize;
    this->port = port;
    serverAddress.sin_family = AF_INET;
    serverAddress.sin_port = htons(port);
    serverAddress.sin_addr.s_addr = INADDR_ANY;
    this->MAX_EVENTS = MAX_EVENTS;
  }

  // make this an int bascially maybe smaller but well see so
  int start() {
    fd = socket(AF_INET, SOCK_NONBLOCK, 0);
    // add the error handling so
    if (fd < 0) {
      std::perror("socket issue");
      return -1;
    }
    if (bind(fd, (struct sockaddr *)&serverAddress, sizeof(serverAddress))) {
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
    // so this is the first event?
    ev.data.fd = fd;
    if (epoll_ctl(epfd, EPOLL_CTL_ADD, fd, &ev) < 0) {
      std::perror("epoll_ctl: server fd");
      close(epfd);
      close(fd);
      return -1;
    }

    run();

    close(epfd);
    close(fd);
    // closed with no errors
    return 1;
  }

  void run() {

    std::vector<epoll_event> events(MAX_EVENTS);

    std::cout << "Listening on port: " << port << "...\n";
    // so this is a while true command so this is he
    while (!closeServer) {
      int n = epoll_wait(epfd, events, MAX_EVENTS, -1);
      if (n < 0) {
        if (errno = EINTR)
          continue;
        std::perror("epoll_wait issue");
        break;
      }
      // so this is the initial epoll thing so
      for (int i = 0; i < n; i++) {
        int f = events[i].data.fd;
        if (f == fd) {
          // a new client
          if (on_accept() == -1)
            continue;
        } else {
          // on read
          if (on_readable(f) == -1)
            continue;
        }
      }
    }
  }

  // thinking about the framing and integration one thing too consider is wha?
  int on_readable(int &client_fd) {
    // here we can recieve data from a client so
    char buffer[1024] = {0};
    ssize_t bytes = recv(client_fd, buffer, sizeof(buffer), 0);

    std::cout << "Message from the client: " << buffer << std::endl;
    if (bytes <= 0) {
      close(client_fd);
      return -1;
    } else {
    }
    return 1;
  }

  // accpecting a new client
  int on_accept() {
    int client_fd = accept(fd, nullptr, nullptr);
    if (client_fd < 0) {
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

private:
  int fd = -1;
  int epfd = -1;
  int port;
  int queueBacklogsize;
  sockaddr_in serverAddress;
  std::atomic<bool> closeServer = 0;
  long long MAX_EVENTS;
};
