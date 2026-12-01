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




*/
class Tcp {
public:
private:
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
