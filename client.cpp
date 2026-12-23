#include "Message.h"
#include <arpa/inet.h>
#include <atomic>
#include <cerrno>
#include <cstdio>
#include <cstring>
#include <iostream>
#include <netinet/in.h>
#include <sys/socket.h>
#include <unistd.h>
#include <utility>
#include <vector>
// the main client class
class ServerClient {
public:
  ServerClient(int port, const std::string &ip = "127.0.0.1") {
    serverAddress.sin_family = AF_INET;
    serverAddress.sin_port = htons(port);
    inet_pton(AF_INET, ip.c_str(), &serverAddress.sin_addr);
  }

  int c_connect() {
    closeconnection = false;
    clientSocketfd = socket(AF_INET, SOCK_STREAM, 0);
    if (clientSocketfd < 0) {
      std::perror("socket error");
      return -1;
    }
    if (connect(clientSocketfd, (struct sockaddr *)&serverAddress,
                sizeof(serverAddress)) < 0) {
      std::perror("connection issue!");
      close(clientSocketfd);
      return -1;
    }
    std::cout << "connected too server" << '\n';
    return 1;
  }
  // so the while loop takes CPU time so what should i do ?
  void run() {
    while (!closeconnection) {
      std::string message;
      std::getline(std::cin, message);
    }
  }
  // was really a test function so
  int c_send(const std::string message) {

    if (send(clientSocketfd, message.data(), message.size(), 0) < 0) {
      std::perror("send issue");
      return -1;
    }
    std::cout << "sent message: " << message << '\n';
    return 1;
  }

  int disconnect() {
    if (clientSocketfd >= 0) {
      closeconnection = true;
      close(clientSocketfd);
      clientSocketfd = -1;
      return 1;
    }
    return -1;
  }

  // the C++ move semantics rubbish so no copying
  ~ServerClient() { disconnect(); }
  // so when we try too construct a new object then we just delete straightaway
  ServerClient(const ServerClient &) = delete;
  ServerClient &operator=(const ServerClient &) = delete;

  // the move constructor
  ServerClient(ServerClient &&other) noexcept
      : clientSocketfd(std::exchange(other.clientSocketfd, -1)),
        serverAddress(other.serverAddress),
        closeconnection(other.closeconnection.load()) {
    other.closeconnection.store(true);
  }
  // the move assignment operator
  ServerClient &operator=(ServerClient &&other) noexcept {
    if (this != &other) {
      disconnect();
      clientSocketfd = std::exchange(other.clientSocketfd, -1);
      serverAddress = other.serverAddress;
      closeconnection.store(other.closeconnection.load());
      other.closeconnection.store(true);
    }
    return *this;
  }

private:
  int clientSocketfd = -1;
  sockaddr_in serverAddress{};
  std::atomic<bool> closeconnection{false};
};

/*

want the server client loop too persist,
so we want a loop in which whatoooo?
so how cn we persist this loop


so we want too send a message over the network in this protocol so

*/

int main() {}
