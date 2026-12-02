#include <arpa/inet.h>
#include <cstring>
#include <functional>
#include <iostream>
#include <netinet/in.h>
#include <sys/socket.h>
#include <unistd.h>
// create the tcp structure so

/*

multiple socket types so
so stores a refrence too the memeory location so


so

accpet TCP connections,

support these message new ORder,cancel,cancel/replace

so

these are directed too the exchange so

end every client an ACK/rejcet for each message, then fill reports as trades
happen so we get the fill reports from the matching engine so that should be
fine so





i need a collection of client fd,sockaddr

so the idea is a client pool but is

so fore the client file descriptors how do we go about assigning them?
since they are pretty much temporary? so
so do i care about managing the client loop so

*/

// define message types here,
//
// create a client side one aswell so
//
//

struct Client {
  int client_fd = -1;
  uint64_t client_id;
  std::vector<char> rx_buffer;
};

class ServerOrderEntry {
public:
  // general message function constructor should start up a server
  ServerOrderEntry(uint16_t port) {
    // set too 0 since we are using TCP
    // fd = socket(AF_INET, SOCK_STREAM, 0);
    addr.sin_family = AF_INET;
    addr.sin_port = htons(port);
    addr.sin_addr.s_addr = htonl(INADDR_ANY);
  }
  bool start() {
    fd = socket(AF_INET, SOCK_STREAM, 0);
    // give a reason for failures
    if (fd == -1) {
      std::cerr << "issue starting up connection";
      return false;
    }
    rv = bind(fd, (const sockaddr *)&addr, sizeof(addr));
    if (rv) {
      std::cerr << "binding issue";
      return false;
    }
    // use SOMAXCONN here which is 128 so better than the 64 that was prev used
    // will scale this up eventually
    listen(fd, SOMAXCONN);
    // so the client fd while loop
    // those connections are pings
  }

  bool s_close() {
    int c = close(fd);
    if (c == -1) {
      std::cerr << "error closing!";
      return false;
    }
    return true;
  }

  bool message() {}

private:
  int rv;
  int fd;
  int port;
  sockaddr_in addr = {};
};

int main() {
  // af_inet is an ipv4 address,
  // sock_stream provides a reliable byte stream so  T
  // 0 selects the appropriate protocols 0 is tcp
  //
  int fd = socket(AF_INET, SOCK_STREAM, 0);
  if (fd == -1) {
    std::cerr << "issue starting up connection!";
    return -1;
  }
  // builds the adress struct in memory so
  sockaddr_in addr = {};
  addr.sin_family = AF_INET;
  // the port number
  addr.sin_port = htons(1234);
  addr.sin_addr.s_addr = htonl(INADDR_ANY);
  // so binds the socket toothe port
  int rv = bind(fd, (const sockaddr *)&addr, sizeof(addr));
  if (rv) {
    std::cerr << "binding issue";
    return -1;
  }
  listen(fd, SOMAXCONN);
  int client_fd = accept(fd, nullptr, nullptr);
  recv(client_fd, buffer, sizeof(buffer), 0);
  send(client_fd, buffer, n, 0);

  // use the file descriptor
  close(fd);
}
