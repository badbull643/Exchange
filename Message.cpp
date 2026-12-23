#include "Message.h"
#include <cstdint>

/*


so header message types,

then,

Length Type padding | MESSAGE

so





*/

// the message types
enum class M_Types : uint8_t {

  // client -> server
  NewOrder = 1,
  Cancel = 2,
  Replace = 3,

  // server -> client
  Ack = 101,
  Reject = 102,
  Fill = 103,
  cancelAck = 104,
};

struct MessageHeader {
  // so we need too specify the fields after the header so
  uint16_t length;
  M_Types type;
  uint8_t padding = 0;
};

struct Message {
  MessageHeader header{sizeof};
}
