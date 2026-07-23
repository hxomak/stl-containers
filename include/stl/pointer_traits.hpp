#ifndef POINTER_TRAITS_H__
#define POINTER_TRAITS_H__

#include <memory>

namespace stl {

namespace _detail {

template <class Ptr>
using _get_first_type = decltype(
[]<template<class, class...> class Pointer, class First,
class... Rest>
(std::type_identity<Pointer<First, Rest...>>)
constexpr noexcept -> std::type_identity<First>
{ return {}; }
(std::type_identity<Ptr>{}));

template <typename Ptr, typename U>
using _rebind_impl_replace_first_arg = decltype(
[]<template<class, class...> class Pointer, class First,
class... Rest>
(std::type_identity<Pointer<First, Rest...>>)
constexpr noexcept -> std::type_identity<Pointer<U, Rest...>>
{ return {}; }
(std::type_identity<Ptr>{}));

template <class Pointer>
struct _element_type_impl {
  using type = _get_first_type<Pointer>::type;
};

template <class Pointer>
requires requires { typename Pointer::element_type; }
struct _element_type_impl<Pointer> {
  using type = Pointer::element_type;
};

template <class Pointer>
struct _diff_type_impl {
  using type = std::ptrdiff_t;
};

template <class Pointer>
requires requires { typename Pointer::difference_type; }
struct _diff_type_impl<Pointer> {
  using type = Pointer::difference_type;
};

template <class Pointer, typename U>
struct _rebind_impl {
  using type = _rebind_impl_replace_first_arg<Pointer, U>::type;
};

template <class Pointer, typename U>
requires requires { typename Pointer::template rebind<U>; }
struct _rebind_impl<Pointer, U> {
  using type = Pointer::template rebind<U>;
};

}

template <class Ptr>
class _pointer_traits_base {
public:
  using _element_type = _detail::_element_type_impl<Ptr>::type;
  using _difference_type = _detail::_diff_type_impl<Ptr>::type;
  template <typename U>
  using _rebind = _detail::_rebind_impl<Ptr, U>::type;
};

template <class Ptr>
class pointer_traits {
public:
  using pointer = Ptr;
  using element_type = _pointer_traits_base<Ptr>::_element_type;
  using difference_type = _pointer_traits_base<Ptr>::_difference_type;
  template <typename U>
  using rebind = _pointer_traits_base<Ptr>::template _rebind<U>;

  static auto
  pointer_to(element_type &r) -> pointer
  requires requires
  { { Ptr::pointer_to(r) } -> std::convertible_to<pointer>; }
  { return Ptr::pointer_to(r); }
};

template <typename T>
class pointer_traits<T *> {
public:
  using pointer = T *;
  using element_type = T;
  using difference_type = ptrdiff_t;
  template <typename U>
  using rebind = U *;

  static auto
  pointer_to(element_type &r) noexcept -> pointer
  { return std::addressof(r); }
};

} // stl

#endif //POINTER_TRAITS_H__
