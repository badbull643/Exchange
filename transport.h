#pragma once

#include "Message.h"
#include <array>
#include <cstddef>
#include <type_traits>

inline constexpr std::size_t MaxMessageSize = 64;

bool send_all(int fd, const void *data, std::size_t len);
bool recv_exact(int fd, void *data, std::size_t len);
bool read_message(int fd, MessageHeader &header,
                  std::array<std::byte, MaxMessageSize> &buf);

template <typename M> bool send_message(int fd, const M &msg) {
  static_assert(std::is_trivially_copyable_v<M>);
  return send_all(fd, &msg, sizeof(M));
}
