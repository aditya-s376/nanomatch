#pragma once

#include <cassert>
#include <cstddef>
#include <cstdint>
#include <cstdlib>
#include <cstring>
#include <limits>
#include <new>
#include <type_traits>
#include <utility>

namespace nm {

class ArenaAllocator {
public:
    explicit ArenaAllocator(std::size_t capacity_bytes, bool prefault = false)
        : base_(nullptr), capacity_(round_capacity(capacity_bytes)) {
        base_ = static_cast<std::byte*>(std::aligned_alloc(64, capacity_));
        if (base_ == nullptr) {
            throw std::bad_alloc{};
        }
        if (prefault) {
            std::memset(base_, 0, capacity_);
        }
    }

    ~ArenaAllocator() { std::free(base_); }

    ArenaAllocator(const ArenaAllocator&) = delete;
    ArenaAllocator& operator=(const ArenaAllocator&) = delete;
    ArenaAllocator(ArenaAllocator&&) = delete;
    ArenaAllocator& operator=(ArenaAllocator&&) = delete;

    void* allocate(std::size_t bytes,
                   std::size_t alignment = alignof(std::max_align_t)) {
        assert(alignment != 0 && (alignment & (alignment - 1)) == 0);
        if (offset_ > std::numeric_limits<std::size_t>::max() - (alignment - 1)) {
            throw std::bad_alloc{};
        }

        std::size_t aligned;
        if (alignment <= 64) {
            aligned = (offset_ + alignment - 1) & ~(alignment - 1);
        } else {
            const auto address =
                reinterpret_cast<std::uintptr_t>(base_ + offset_);
            const auto mask = static_cast<std::uintptr_t>(alignment - 1);
            const std::size_t padding =
                static_cast<std::size_t>((-address) & mask);
            if (padding > std::numeric_limits<std::size_t>::max() - offset_) {
                throw std::bad_alloc{};
            }
            aligned = offset_ + padding;
        }
        if (aligned > capacity_ || bytes > capacity_ - aligned) {
            throw std::bad_alloc{};
        }

        void* result = base_ + aligned;
        offset_ = aligned + bytes;
        return result;
    }

    template <class T, class... Args>
    T* create(Args&&... args) {
        static_assert(std::is_trivially_destructible_v<T>,
                      "ArenaAllocator does not run object destructors");
        return ::new (allocate(sizeof(T), alignof(T))) T(std::forward<Args>(args)...);
    }

    template <class T>
    T* allocate_array(std::size_t n) {
        if (n > std::numeric_limits<std::size_t>::max() / sizeof(T)) {
            throw std::bad_alloc{};
        }
        return static_cast<T*>(allocate(n * sizeof(T), alignof(T)));
    }

    void reset() noexcept { offset_ = 0; }

    std::size_t used() const noexcept { return offset_; }
    std::size_t capacity() const noexcept { return capacity_; }

private:
    static std::size_t round_capacity(std::size_t capacity_bytes) {
        constexpr std::size_t alignment = 64;
        constexpr std::size_t padding = alignment - 1;
        if (capacity_bytes > std::numeric_limits<std::size_t>::max() - padding) {
            throw std::bad_alloc{};
        }
        return (capacity_bytes + padding) & ~padding;
    }

    std::byte* base_;
    std::size_t capacity_;
    std::size_t offset_ = 0;
};

}  // namespace nm
