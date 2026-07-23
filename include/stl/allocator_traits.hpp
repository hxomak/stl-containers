#ifndef ALLOCATOR_TRAITS_H__
#define ALLOCATOR_TRAITS_H__

#include "memory.hpp"

#include <limits>
#include <memory>
#include <type_traits>
#include <utility>

namespace stl {

namespace _detail {

template<class Alloc, class Default>
struct _pointer_impl {
  using type = Default;
};

template<class Alloc, class Default>
requires requires { typename Alloc::pointer; }
struct _pointer_impl<Alloc, Default> {
  using type = typename Alloc::pointer;
};

template<class Alloc, class Default>
struct _const_pointer_impl {
  using type = Default;
};

template<class Alloc, class Default>
requires requires { typename Alloc::const_pointer; }
struct _const_pointer_impl<Alloc, Default> {
  using type = typename Alloc::const_pointer;
};

template<class Alloc, class Default>
struct _void_pointer_impl {
  using type = Default;
};

template<class Alloc, class Default>
requires requires { typename Alloc::void_pointer; }
struct _void_pointer_impl<Alloc, Default> {
  using type = typename Alloc::void_pointer;
};

template<class Alloc, class Default>
struct _const_void_pointer_impl {
  using type = Default;
};

template<class Alloc, class Default>
requires requires { typename Alloc::const_void_pointer; }
struct _const_void_pointer_impl<Alloc, Default> {
  using type = typename Alloc::const_void_pointer;
};

template<class Alloc, class Default>
struct _difference_type_impl {
  using type = Default;
};

template<class Alloc, class Default>
requires requires { typename Alloc::difference_type; }
struct _difference_type_impl<Alloc, Default> {
  using type = typename Alloc::difference_type;
};

template<class Alloc, class Default>
struct _size_type_impl {
  using type = Default;
};

template<class Alloc, class Default>
requires requires { typename Alloc::size_type; }
struct _size_type_impl<Alloc, Default> {
  using type = typename Alloc::size_type;
};

template<class Alloc, class Default>
struct _pocca_impl {
  using type = Default;
};

template<class Alloc, class Default>
requires requires { typename Alloc::propagate_on_container_copy_assignment; }
struct _pocca_impl<Alloc, Default> {
  using type = typename Alloc::propagate_on_container_copy_assignment;
};

template<class Alloc, class Default>
struct _pocma_impl {
  using type = Default;
};

template<class Alloc, class Default>
requires requires { typename Alloc::propagate_on_container_move_assignment; }
struct _pocma_impl<Alloc, Default> {
  using type = typename Alloc::propagate_on_container_move_assignment;
};

template<class Alloc, class Default>
struct _pocs_impl {
  using type = Default;
};

template<class Alloc, class Default>
requires requires { typename Alloc::propagate_on_container_swap; }
struct _pocs_impl<Alloc, Default> {
  using type = typename Alloc::propagate_on_container_swap;
};

template<class Alloc, class Default>
struct _is_always_equal_impl {
  using type = Default;
};

template<class Alloc, class Default>
requires requires { typename Alloc::is_always_equal; }
struct _is_always_equal_impl<Alloc, Default> {
  using type = typename Alloc::is_always_equal;
};

}

template<class Alloc>
class _allocator_traits_base {
  template <typename T>
  using _alloc_rebind_change_first_arg = decltype(
  []<template<class, class...> class A, class U, class... Args>
  (std::type_identity_t<A<U, Args...>>)
  constexpr noexcept
  ->  std::type_identity_t<A<T, Args...>>
  { return {}; }
  (std::type_identity_t<Alloc>{}));

  template <typename T>
  struct _rebind_impl {
    using type = _alloc_rebind_change_first_arg<T>;
  };

  template <typename T>
  requires requires { typename Alloc::template rebind<T>; }
  struct _rebind_impl<T> {
    using type = Alloc::template rebind<T>;
  };

public:
  using allocator_type = Alloc;

  using value_type = Alloc::value_type;

  using _pointer = _detail::_pointer_impl<Alloc, value_type*>::type;

  using _const_pointer = _detail::_const_pointer_impl<Alloc,
  typename std::pointer_traits<_pointer>::template rebind<const value_type>
  >::type;

  using _void_pointer = _detail::_void_pointer_impl<Alloc,
  typename std::pointer_traits<_pointer>::template rebind<void>>::type;

  using _const_void_pointer = _detail::_const_void_pointer_impl<Alloc,
  typename std::pointer_traits<_pointer>::template rebind<const void>
  >::type;

  using _difference_type = _detail::_difference_type_impl<Alloc,
  typename std::pointer_traits<_pointer>::difference_type>::type;

  using _size_type = _detail::_size_type_impl<Alloc,
  std::make_unsigned_t<_difference_type>>::type;

  using _propagate_on_container_copy_assignment =
  _detail::_pocca_impl<Alloc, std::false_type>::type;

  using _propagate_on_container_move_assignment =
  _detail::_pocma_impl<Alloc, std::false_type>::type;

  using _propagate_on_container_swap =
  _detail::_pocs_impl<Alloc, std::false_type>::type;

  using _is_always_equal =
  _detail::_is_always_equal_impl<Alloc, std::is_empty<Alloc>>::type;

  template<class T>
  using _alloc_rebind = _rebind_impl<T>::type;
};

template <class Alloc>
class allocator_traits {
public:
  using allocator_type = Alloc;

  using value_type = Alloc::value_type;

  using pointer = _allocator_traits_base<Alloc>::_pointer;

  using const_pointer = _allocator_traits_base<Alloc>::_const_pointer;

  using void_pointer = _allocator_traits_base<Alloc>::_void_pointer;

  using const_void_pointer = _allocator_traits_base<Alloc>
  ::_const_void_pointer;

  using difference_type = _allocator_traits_base<Alloc>
  ::_difference_type;

  using size_type = _allocator_traits_base<Alloc>::_size_type;

  using propagate_on_container_copy_assignment =
  _allocator_traits_base<Alloc>::_propagate_on_container_copy_assignment;

  using propagate_on_container_move_assignment =
  _allocator_traits_base<Alloc>::_propagate_on_container_move_assignment;

  using propagate_on_container_swap =
  _allocator_traits_base<Alloc>::_propagate_on_container_swap;

  using is_always_equal = _allocator_traits_base<Alloc>::_is_always_equal;

  template <class T>
  using rebind_alloc = _allocator_traits_base<Alloc>
  ::template _alloc_rebind<T>;

  template<class T>
  using rebind_traits = allocator_traits<rebind_alloc<T>>;

  static constexpr auto
  allocate(Alloc &a, size_type n) -> pointer
  { return a.allocate(n); }

  static constexpr auto
  allocate(Alloc &a, size_type n, const_void_pointer hint) -> pointer {
    if constexpr (requires { a.allocate(n, hint); })
      return a.allocate(n, hint);
    return a.allocate(n);
  }

  static constexpr auto
  deallocate(Alloc &a, pointer p, size_type n) -> void
  { a.deallocate(p, n); }

  template<class T> static constexpr auto
  construct(Alloc &a, T *p, auto &&...args)
  noexcept(noexcept(_s_construct(a, p,
  std::forward<decltype(args)>(args)...)))
  -> decltype(auto)
  { return _s_construct(a, p, std::forward<decltype(args)>(args)...); }

  template<class T> static constexpr auto
  destroy(Alloc &a, T *p)
  noexcept(noexcept(_s_destroy(a, p))) -> void
  { _s_destroy(a, p); }

  static constexpr auto
  max_size(const Alloc &a) noexcept -> size_type {
    if constexpr (requires { a.max_size(); })
      return a.max_size();
    return std::numeric_limits<size_type>::max() / sizeof(value_type);
  }

  static constexpr auto
  select_on_container_copy_construction(const Alloc &a) -> Alloc {
    if constexpr (requires { a.select_on_container_copy_construction(); })
      return a.select_on_container_copy_construction();
    return a;
  }

private:
  template<class T> static constexpr auto
  _s_construct(Alloc &a, T *p, auto &&...args)
  noexcept(noexcept(a.construct(p, std::forward<decltype(args)>(args)...)))
  -> decltype(auto)
  requires requires { a.construct(p,
  std::forward<decltype(args)>(args)...); }
  { return a.construct(p, std::forward<decltype(args)>(args)...); }

  template<class T> static constexpr auto
  _s_construct(Alloc &a, T *p, auto &&...args)
  noexcept(std::is_nothrow_constructible_v<value_type, decltype(args)...>)
  -> decltype(auto)
  requires (!requires { a.construct(p,
  std::forward<decltype(args)>(args)...); })
  { return construct_at(p, std::forward<decltype(args)>(args)...); }

  template<class T> static constexpr auto
  _s_destroy(Alloc &a, T *p)
  noexcept(noexcept(a.destroy(p))) -> void
  requires requires { a.destroy(p); }
  { a.destroy(p); }

  template<class T> static constexpr auto
  _s_destroy(Alloc &a, T *p)
  noexcept(std::is_nothrow_destructible_v<value_type>) -> void
  requires (!requires { a.destroy(p); })
  { destroy_at(p); }
};

} // stl

#endif //ALLOCATOR_TRAITS_H__
