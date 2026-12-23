#pragma once

#include <bit>
#include <cstdint>
#include <type_traits>

// little endian guard
//
static_assert(std::endian::native == std::endian::little,
              "Protocol wire format requires a little-endian target");
// Message types
enum class MessageType : uint8_t {
  // Client to server
  NewOrder = 1,
  Cancel = 2,
  Replace = 3,

  // Server to client
  Ack = 101,
  Reject = 102,
  Fill = 103,
  CancelAck = 104,
};

enum class Side : uint8_t {
  Buy = 1,
  Sell = 2,
};

enum class OrderType : uint8_t {
  Limit = 1,
  Market = 2,
};

// Pack structs on 1-byte boundaries to prevent compiler padding on the wire so
// it doesnt fuck up the tcp stream
#pragma pack(push, 1)

struct MessageHeader {
  // Total message size in bytes
  uint16_t length;
  MessageType type;
  uint8_t padding = 0;
};

// Server to client
struct AckMsg {
  MessageHeader header;
  uint64_t client_order_id;
  uint64_t server_order_id;

  constexpr AckMsg(uint64_t client_id = 0, uint64_t server_id = 0) noexcept
      : header{static_cast<uint16_t>(sizeof(AckMsg)), MessageType::Ack, 0},
        client_order_id(client_id), server_order_id(server_id) {}
};

struct RejectMsg {
  MessageHeader header;
  uint64_t client_order_id;
  uint16_t reason;

  constexpr RejectMsg(uint64_t client_id = 0,
                      uint16_t reject_reason = 0) noexcept
      : header{static_cast<uint16_t>(sizeof(RejectMsg)), MessageType::Reject,
               0},
        client_order_id(client_id), reason(reject_reason) {}
};

struct FillMsg {
  MessageHeader header;
  uint64_t client_order_id;

  constexpr explicit FillMsg(uint64_t client_id = 0) noexcept
      : header{static_cast<uint16_t>(sizeof(FillMsg)), MessageType::Fill, 0},
        client_order_id(client_id) {}
};

struct CancelAckMsg {
  MessageHeader header;
  uint64_t client_order_id;

  constexpr explicit CancelAckMsg(uint64_t client_id = 0) noexcept
      : header{static_cast<uint16_t>(sizeof(CancelAckMsg)),
               MessageType::CancelAck, 0},
        client_order_id(client_id) {}
};

// Client to server
struct NewOrderMsg {
  MessageHeader header;
  uint64_t client_order_id;
  uint64_t symbol;
  uint32_t quantity;
  Side side;
  OrderType order_type;

  constexpr NewOrderMsg(uint64_t client_id = 0, uint64_t sym = 0,
                        uint32_t qty = 0, Side s = Side::Buy,
                        OrderType type = OrderType::Limit) noexcept
      : header{static_cast<uint16_t>(sizeof(NewOrderMsg)),
               MessageType::NewOrder, 0},
        client_order_id(client_id), symbol(sym), quantity(qty), side(s),
        order_type(type) {}
};

struct CancelMsg {
  MessageHeader header;
  uint64_t client_order_id;

  constexpr explicit CancelMsg(uint64_t client_id = 0) noexcept
      : header{static_cast<uint16_t>(sizeof(CancelMsg)), MessageType::Cancel,
               0},
        client_order_id(client_id) {}
};

struct ReplaceMsg {
  MessageHeader header;
  uint64_t client_order_id;

  constexpr explicit ReplaceMsg(uint64_t client_id = 0) noexcept
      : header{static_cast<uint16_t>(sizeof(ReplaceMsg)), MessageType::Replace,
               0},
        client_order_id(client_id) {}
};

#pragma pack(pop)

// Compile-time checks to guard wire layout
static_assert(sizeof(MessageHeader) == 4);
static_assert(sizeof(AckMsg) == 20);
static_assert(sizeof(RejectMsg) == 14);
static_assert(sizeof(FillMsg) == 12);
static_assert(sizeof(CancelAckMsg) == 12);
static_assert(sizeof(NewOrderMsg) == 26);
static_assert(sizeof(CancelMsg) == 12);
static_assert(sizeof(ReplaceMsg) == 12);

static_assert(std::is_trivially_copyable_v<MessageHeader>);
static_assert(std::is_trivially_copyable_v<AckMsg>);
static_assert(std::is_trivially_copyable_v<RejectMsg>);
static_assert(std::is_trivially_copyable_v<FillMsg>);
static_assert(std::is_trivially_copyable_v<CancelAckMsg>);
static_assert(std::is_trivially_copyable_v<NewOrderMsg>);
static_assert(std::is_trivially_copyable_v<CancelMsg>);
static_assert(std::is_trivially_copyable_v<ReplaceMsg>);
