#ifndef MEMORY_H__
#define MEMORY_H__

#include "allocator_traits.hpp"
#include "move_iterator.hpp"

#include <memory>
#include <utility>

namespace stl {

namespace _detail {

template <typename ForwardIt, typename Allocator> constexpr auto
_destroy(ForwardIt first, ForwardIt last, Allocator &a) -> void {
  using _traits = allocator_traits<Allocator>;
  for (; first != last; ++first)
    _traits::destroy(a, std::addressof(*first));
}

} // _detail

template <typename T, typename... Args>
constexpr auto
construct_at(T *loc, Args &&...args)
noexcept(noexcept(::new(static_cast<void*>(nullptr))
T(std::declval<Args>()...)))
-> decltype(::new(static_cast<void*>(nullptr))
T(std::declval<Args>()...))
{ return ::new(static_cast<void*>(loc)) T(std::forward<Args>(args)...); }

template <typename T>
constexpr auto
destroy_at(T *loc) -> void {
  if constexpr (std::is_array_v<T>) {
    for (auto &i : *loc)
      destroy_at(std::addressof(i));
  }
  else
    loc->~T();
}

template <typename ForwardIt, typename Size, typename Alloc>
constexpr auto
uninitialized_default_n_a(ForwardIt first, Size n, Alloc &alloc)
-> ForwardIt {
  ForwardIt cur = first;
  try {
    using _traits = allocator_traits<Alloc>;
    for (; n > 0; --n, static_cast<void>(++cur))
      _traits::construct(alloc, std::addressof(*cur));
    return cur;
  } catch(...) {
    _detail::_destroy(first, cur, alloc);
    throw;
  }
}

template<typename ForwardIt, typename Size, typename T, typename Alloc>
constexpr auto
uninitialized_fill_n_a(ForwardIt first, Size n, const T& v,
Alloc& alloc) -> ForwardIt {
  ForwardIt cur = first;
  try {
    using _traits = allocator_traits<Alloc>;
    for (; n > 0; --n, static_cast<void>(++cur))
      _traits::construct(alloc, std::addressof(*cur), v);
    return cur;
  } catch(...) {
    _detail::_destroy(first, cur, alloc);
    throw;
  }
}

template<typename InputIt, typename ForwardIt, typename Alloc> constexpr
auto
uninitialized_copy_a(InputIt first, InputIt last,
ForwardIt result, Alloc& alloc) -> ForwardIt {
  ForwardIt cur = result;
  try {
    using _traits = allocator_traits<Alloc>;
    for (; first != last; ++first, (void)++cur)
      _traits::construct(alloc, std::addressof(*cur), *first);
    return cur;
  } catch(...) {
    _detail::_destroy(result, cur, alloc);
    throw;
  }
}

template<typename InputIt, typename ForwardIt, typename Alloc>
constexpr auto
uninitialized_move_a(InputIt first, InputIt last,
ForwardIt result, Alloc& alloc) -> ForwardIt {
  return uninitialized_copy_a(make_move_iterator(first),
  make_move_iterator(last), result, alloc);
}

}

#endif //MEMORY_H__
