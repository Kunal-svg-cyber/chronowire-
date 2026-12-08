#pragma once
#include <array>
#include <atomic>
#include <bit>
#include <cstddef>
#include <optional>

namespace cw {

// single-producer queue bound krna padega
// Invariants mein keval ek producer thread try_push call krega aur
// consumer thread bhi keval ek baar try_pop call krana h
// Capacity 2 ki power m hona chahiye


// Lock-free (not claimed wait-free). Construction k baad dynamic allocation na krna 
template <typename T, std::size_t Capacity>
class SpscRingBuffer {
  static_assert(std::has_single_bit(Capacity), "Capacity must be power of two");
  static_assert(std::atomic<std::size_t>::is_always_lock_free);
  static constexpr std::size_t kMask = Capacity - 1;
  static constexpr std::size_t kCacheLine = 64;  // tuning choice, not universal

 public:
  bool try_push(const T& v) noexcept {
    const auto head = head_.load(std::memory_order_relaxed);
    if (head - cached_tail_ == Capacity) {  // looks full: refresh
      cached_tail_ = tail_.load(std::memory_order_acquire);
      if (head - cached_tail_ == Capacity) return false;
    }
    buf_[head & kMask] = v;
    head_.store(head + 1, std::memory_order_release);
    return true;
  }







//iste aage aur likhna h 
