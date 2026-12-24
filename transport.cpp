#include "Message.h"
#include <array>
#include <cerrno>
#include <cstring>
#include <sys/socket.h>
#include <sys/types.h>
constexpr std::size_t MaxMessageSize = 64;

bool send_all(int fd, const void *data, std::size_t len) {
  // cast cus cant do pointer arith on void ptr
  const auto *ptr = static_cast<const std::byte *>(data);
  std::size_t sent = 0;

  while (sent < len) {
    ssize_t n = ::send(fd, ptr + sent, len - sent, 0);
    if (n > 0) {
      sent += static_cast<std::size_t>(n);
    } else if (n == -1 && errno == EINTR) {
      continue;
    } else {
      return false;
    }
  }

  return true;
}

bool recv_exact(int fd, void *data, std::size_t len) {
  auto *ptr = static_cast<std::byte *>(data);
  std::size_t received = 0;
  while (received < len) {
    ssize_t n = ::recv(fd, ptr + received, len - received, 0);
    if (n > 0) {
      received += static_cast<std::size_t>(n);
    } else if (n == -1 && errno == EINTR) {
      continue;
    } else {
      return false;
    }
  }
  return true;
}
template <typename M> bool send_message(int fd, const M &msg) {
  // template bs
  static_assert(std::is_trivially_copyable_v<M>);
  return send_all(fd, &msg, sizeof(M));
}

bool read_message(int fd, MessageHeader &header,
                  std::array<std::byte, MaxMessageSize> &buf) {
  // read header first
  if (!recv_exact(fd, buf.data(), sizeof(MessageHeader))) {
    return false;
  }
  // copy the data fro
  std::memcpy(&header, buf.data(), sizeof(MessageHeader));
  if (header.length < sizeof(MessageHeader) || header.length > buf.size()) {
    return false;
  }
  std::size_t payload_len = header.length - sizeof(MessageHeader);
  return recv_exact(fd, buf.data() + sizeof(MessageHeader), payload_len);
}
