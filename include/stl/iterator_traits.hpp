#ifndef ITERATOR_TRAITS_H__
#define ITERATOR_TRAITS_H__

#include <cstddef>
#include <iterator>
#include <concepts>
#include <type_traits>

namespace stl {

struct input_iterator_tag : std::input_iterator_tag { };

struct output_iterator_tag : std::output_iterator_tag { };

struct forward_iterator_tag : std::forward_iterator_tag { };

struct bidirectional_iterator_tag : std::bidirectional_iterator_tag { };

struct random_access_iterator_tag : std::random_access_iterator_tag { };

struct contiguous_iterator_tag : std::contiguous_iterator_tag { };

namespace _detail {

template<class It>
struct _arrow_result_impl {
  using type = void;
};

template<class It>
requires requires (It& i) { i.operator->(); }
struct _arrow_result_impl<It> {
  using type = decltype(std::declval<It&>().operator->());
};

template<class It>
struct _deref_result_impl {
  using type = void;
};

template<class It>
requires requires (It& i) { *i; }
struct _deref_result_impl<It> {
  using type = decltype(*std::declval<It&>());
};

template<class It>
struct _incrementable_diff_impl {
  using type = void;
};f

template<class It>
requires requires { typename std::incrementable_traits<It>
::difference_type; }
struct _incrementable_diff_impl<It> {
  using type = typename std::incrementable_traits<It>::difference_type;
};

template<class It, class Default>
struct _difference_type_impl {
  using type = Default;
};

template<class It, class Default>
requires requires { typename It::difference_type; }
struct _difference_type_impl<It, Default> {
  using type = typename It::difference_type;
};

template<class It, class Default>
struct _value_type_impl {
  using type = Default;
};

template<class It, class Default>
requires requires { typename It::value_type; }
struct _value_type_impl<It, Default> {
  using type = typename It::value_type;
};

template<class It, class Default>
struct _pointer_impl {
  using type = Default;
};

template<class It, class Default>
requires requires { typename It::pointer; }
struct _pointer_impl<It, Default> {
  using type = typename It::pointer;
};

template<class It, class Default>
struct _reference_impl {
  using type = Default;
};

template<class It, class Default>
requires requires { typename It::reference; }
struct _reference_impl<It, Default> {
  using type = typename It::reference;
};

template<class It, class Default>
struct _iterator_category_impl {
  using type = Default;
};

template<class It, class Default>
requires requires { typename It::iterator_category; }
struct _iterator_category_impl<It, Default> {
  using type = typename It::iterator_category;
};

} // _detail

template<class It>
struct _iterator_traits_base {
private:
  using _default_ptr   = _detail::_arrow_result_impl<It>::type;
  using _default_ref   = _detail::_deref_result_impl<It>::type;
  using _default_dif_t = _detail::_incrementable_diff_impl<It>::type;

public:
  using _difference_type   =
  _detail::_difference_type_impl<It, _default_dif_t>::type;
  using _value_type        =
  _detail::_value_type_impl<It, void>::type;
  using _pointer            =
  _detail::_pointer_impl<It, _default_ptr>::type;
  using _reference          =
  _detail::_reference_impl<It, _default_ref>::type;
  using _iterator_category  =
  _detail::_iterator_category_impl<It, output_iterator_tag>::type;
};

template<class It>
struct iterator_traits {
  using difference_type    = _iterator_traits_base<It>::_difference_type;
  using value_type         = _iterator_traits_base<It>::_value_type;
  using pointer            = _iterator_traits_base<It>::_pointer;
  using reference          = _iterator_traits_base<It>::_reference;
  using iterator_category  = _iterator_traits_base<It>::_iterator_category;
};

template<class T>
requires std::is_object_v<T>
struct iterator_traits<T *> {
  using difference_type    = std::ptrdiff_t;
  using value_type         = std::remove_cv_t<T>;
  using pointer            = T *;
  using reference          = T &;
  using iterator_category  = contiguous_iterator_tag;
};

} // stl

#endif //ITERATOR_TRAITS_H__
