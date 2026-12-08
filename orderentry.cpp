#include <arpa/inet.h>
#include <cstring>
#include <functional>
#include <iostream>
#include <mutex>
#include <netinet/in.h>
#include <sys/socket.h>
#include <thread>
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

we want a structure which can accept incoming client connections so


create the client struct so
for example a client sends a syn then ack etc if the connection is accpected
then were good so

handle partial reads and writes correctly and slow or disconnected clients
without stalling other clients so

a while loop is ridcoulse so

if a client closes the connection so

store a struct full of clients and their fds so their connections so

a vector maybe ?
//so we run this on a seperate thread so


*/
struct Client {
  int client_fd = -1;
  uint64_t client_id;
  std::vector<char> rx_buffer;

  Client(int client_fd, uint64_t client_id) {
    this->client_fd = client_fd;
    this->client_id = client_id;
    // 1024 bytes atm but resize later
    rx_buffer.resize(1024);
  }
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
    ClientConn.resize(SOMAXCONN + 1);
  }

  // only one thread can process this start function at a time so
  bool start() {
    std::lock_guard<std::mutex> lock(m);
    fd = socket(AF_INET, SOCK_STREAM, 0);
    // give a reason for failures
    if (fd == -1) {
      std::cerr << "issue starting up connection";
      return false;
    }
    // binds the
    rv = bind(fd, (const sockaddr *)&addr, sizeof(addr));
    if (rv) {
      std::cerr << "binding issue";
      return false;
    }
    // use SOMAXCONN here which is 128 so better than the 64 that was prev used
    // will scale this up eventually
    listen(fd, SOMAXCONN);
    // here we start up a thread so
    //  so the client fd while loop
  }

  bool accept_connect() {
    std::lock_guard<std::mutex> lock(m);
    loop_exit = 1;
    // the exit condition
    // last client disconnects then loop closes and server stops?
    //  accept connections should close when
    //

    while (loop_exit) {
      int client_fd = accept(fd, nullptr, nullptr);
      // the client id needs too better
      ClientConn[client_fd] = Client(client_fd, client_counter);
      if (client_fd == -1) {
        // so reject the connection
        std::cerr << "error with client connection" << '\n';
        continue;
      }
    }
  }
  // so when loop exit is called the client accpeting loop thread ends
  void exit() {
    std::lock_guard<std::mutex> lock(m);
    loop_exit = 0;
    close(fd);
    return;
  }

  // so accepting connections so what do i do here so?
  //  so this closes the connection so
  bool s_close() {
    int c = close(fd);
    if (c == -1) {
      std::cerr << "error closing!";
      return false;
    }
    return true;
  }

  bool send_message() {}

  bool recieve_message() {}

private:
  int rv;
  // the server fd
  int fd;
  int port;
  int loop_exit = 0;
  sockaddr_in addr = {};
  // so the current list of clients so we wanna be able too query this list
  // easily so \ we preallocate some size too it so we know how many
  // filedescribtors we need so indexed via fd so
  //
  // should be indexed via client id not client fd
  std::vector<clientaddr_in> cached_clientaddr;
  std::vector<Client> ClientConn;
  // the shared mutex
  std::mutex m;
  std::thread accept;
  uint64_t client_counter = 0;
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
