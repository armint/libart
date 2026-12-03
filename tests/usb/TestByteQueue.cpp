#include "usb/ByteQueue.h"
#include <array>
#include <cstdint>
#include <doctest/doctest.h>

using art::usb::detail::ByteQueue;

TEST_CASE("[usb::detail::ByteQueue] keeps the order across the end of the storage") {
   std::array<uint8_t, 4> storage{};
   ByteQueue queue(storage.data(), storage.size());
   CHECK(queue.empty());
   CHECK(queue.available() == 4u);

   for(uint8_t value = 1u; value <= 3u; ++value) {
      queue.push(value);
   }
   queue.pop(2u);
   // The next pushes wrap to the start of the storage.
   queue.push(4u);
   queue.push(5u);
   queue.push(6u);
   CHECK(queue.size() == 4u);
   CHECK(queue.available() == 0u);
   CHECK(queue.front() == 3u);
   CHECK(queue[1] == 4u);
   CHECK(queue[3] == 6u);

   queue.pop();
   CHECK(queue.front() == 4u);
   queue.pop(3u);
   CHECK(queue.empty());

   queue.push(7u);
   queue.clear();
   CHECK(queue.empty());
   CHECK(queue.available() == 4u);
}
