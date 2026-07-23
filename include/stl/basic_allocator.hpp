#ifndef BASIC_ALLOCATOR_H__
#define BASIC_ALLOCATOR_H__

#include <type_traits>
#include <cstddef>

namespace stl {

template <typename T>
class basic_allocator {
public:
  using value_type = T;
  using size_type = std::size_t;
  using difference_type = std::ptrdiff_t;
  using propagate_on_container_move_assignment = std::true_type;
  using is_always_equal = std::true_type;

  constexpr
  basic_allocator() noexcept
  { }

  constexpr
  basic_allocator(const basic_allocator &) noexcept
  { }

  template <typename U> constexpr
  basic_allocator(const basic_allocator<U> &) noexcept
  { }

  auto
  operator=(const basic_allocator &) -> basic_allocator & = default;

  ~basic_allocator() noexcept
  { }

  [[nodiscard]] constexpr auto
  allocate(const std::size_t n) -> value_type * {
    return static_cast<value_type *>(
    ::operator new(n * sizeof(value_type)));
  }

  constexpr auto
  deallocate(value_type *p, const std::size_t n) -> void
  { ::operator delete(p, n * sizeof(value_type)); }

  friend constexpr auto
  operator==(const basic_allocator &, const basic_allocator &) noexcept
  -> bool
  { return true; }
};

template<typename T1, typename T2> constexpr auto
operator==(const basic_allocator<T1> &, const basic_allocator<T2> &)
noexcept -> bool
{ return true; }

} // /stl

#endif //BASIC_ALLOCATOR_H__
