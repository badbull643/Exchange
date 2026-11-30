#include <arpa/inet.h>
#include <cstring>
#include <functional>
#include <iostream>
#include <netinet/in.h>
#include <sys/socket.h>
#include <unistd.h>
// create the tcp structure so

class Tcp {
public:
private:
};

int main() {
  int fd = socket(AF_INET, SOCK_STREAM, 0);
  if (fd == -1) {
    std::cerr << "issue starting up connection!";
    return -1;
  }
  sockaddr_in addr = {};
  addr.sin_family = AF_INET;
  // the port number
  addr.sin_port = ntohs(1234);
  addr.sin_addr.s_addr = ntohl(0);
  // so binds the socket toothe port
  int rv = bind(fd, (const sockaddr *)&addr, sizeof(addr));
  if (rv) {
    std::cerr << "binding issue";
    return -1;
  }
}
