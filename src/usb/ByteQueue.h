#pragma once

#include <cstddef>
#include <cstdint>

namespace art::usb::detail {

/**
 * @brief A byte FIFO with a fixed capacity, on storage that the owner supplies.
 *
 * The queue of CdcAcmFunctionBase. It replaces etl::circular_buffer there: it needs less code and less RAM, and the
 * storage is a plain byte array of the owner. Not interrupt-safe: producer and consumer run in the same context.
 */
class ByteQueue {
   public:
   /// `storage` must hold `capacity` bytes (at least 1) and stay valid as long as the queue.
   ByteQueue(uint8_t *storage, size_t capacity)
      : storage_(storage)
      , capacity_(capacity) {
   }

   [[nodiscard]] size_t size() const {
      return size_;
   }

   /// The free room in bytes.
   [[nodiscard]] size_t available() const {
      return capacity_ - size_;
   }

   [[nodiscard]] bool empty() const {
      return size_ == 0u;
   }

   /// The oldest byte. The queue must not be empty.
   [[nodiscard]] uint8_t front() const {
      return storage_[head_];
   }

   /// The byte at `index` from the front, below size().
   [[nodiscard]] uint8_t operator[](size_t index) const {
      return storage_[wrap(head_ + index)];
   }

   /// Appends a byte. The caller makes sure that available() is not 0.
   void push(uint8_t value) {
      storage_[wrap(head_ + size_)] = value;
      ++size_;
   }

   /// Removes `count` bytes, at most size(), from the front.
   void pop(size_t count = 1u) {
      head_ = wrap(head_ + count);
      size_ -= count;
   }

   void clear() {
      head_ = 0u;
      size_ = 0u;
   }

   private:
   /// Index into storage_ for an offset below 2 * capacity_.
   [[nodiscard]] size_t wrap(size_t index) const {
      return index >= capacity_ ? index - capacity_ : index;
   }

   uint8_t *storage_;
   size_t capacity_;
   size_t head_{ 0u };
   size_t size_{ 0u };
};

} // namespace art::usb::detail
