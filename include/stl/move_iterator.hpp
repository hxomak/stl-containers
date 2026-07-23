#ifndef MOVE_ITERATOR_H__
#define MOVE_ITERATOR_H__

#include "iterator_traits.hpp"

#include <iterator>
#include <concepts>
#include <type_traits>
#include <utility>

namespace stl {

namespace _detail {

template<typename Cat, typename Limit, typename Otherwise = Cat>
using _weaken_iter_cat
= std::conditional_t<std::derived_from<Cat, Limit>, Limit, Otherwise>;

template <typename It>
struct _move_it_cat {
  using iterator_category = output_iterator_tag;
};

template <typename It>
requires requires { iterator_traits<It>::iterator_category; }
struct _move_it_cat<It> {
  using iterator_category = _weaken_iter_cat<typename iterator_traits<It>
  ::iterator_category,
  random_access_iterator_tag>;
};

}

template<typename Iterator>
class move_iterator : _detail::_move_it_cat<Iterator> {
  using _traits_type = iterator_traits<Iterator>;

  template<typename> friend class move_iterator;

  template<typename Iter>
  static constexpr bool _convertible = !std::is_same_v<Iter, Iterator>
  && std::convertible_to<const Iter&, Iterator>;

public:
  using iterator_type = Iterator;
  using iterator_category = _detail::_move_it_cat<Iterator>
  ::iterator_category;
  using value_type = iterator_traits<Iterator>::value_type;
  using difference_type = iterator_traits<Iterator>::difference_type;
  using pointer = Iterator;
  using reference = std::conditional_t<
  std::is_reference_v<std::iter_reference_t<Iterator> >,
  std::remove_reference_t<std::iter_reference_t<Iterator> > &&,
  decltype(*std::declval<Iterator &>())>;

  constexpr
  move_iterator() noexcept(noexcept(Iterator()))
  : m_current()
  { }

  constexpr explicit
  move_iterator(iterator_type it)
  : m_current(std::move(it))
  { }

  template<typename Iter> constexpr
  move_iterator(const move_iterator<Iter> &o) requires _convertible<Iter>
  : m_current(o.m_current)
  { }

  template<typename Iter> constexpr auto
  operator=(const move_iterator<Iter> &o) -> move_iterator &
  requires _convertible<Iter> && std::assignable_from<Iterator &, Iter> {
    m_current = o.m_current;
    return *this;
  }

  [[nodiscard]] constexpr auto
  base() const & noexcept -> const iterator_type &
  { return m_current; }

  [[nodiscard]] constexpr auto
  base() const && -> iterator_type
  { return std::move(m_current); }

  constexpr auto
  operator*() const -> reference
  { return static_cast<reference>(*m_current); }

  constexpr auto
  operator->() const -> pointer
  { return m_current; }

  constexpr auto
  operator++() -> move_iterator & {
    ++m_current;
    return *this;
  }

  constexpr auto
  operator++(int) -> move_iterator {
    move_iterator tmp = *this;
    ++m_current;
    return tmp;
  }

  constexpr auto
  operator--() -> move_iterator & {
    --m_current;
    return *this;
  }

  constexpr auto
  operator--(int) -> move_iterator {
    move_iterator tmp = *this;
    --m_current;
    return tmp;
  }

  constexpr auto
  operator+(difference_type n) const -> move_iterator
  { return move_iterator(m_current + n); }

  constexpr auto
  operator+=(difference_type n) -> move_iterator & {
    m_current += n;
    return *this;
  }

  constexpr auto
  operator-(difference_type n) const -> move_iterator
  { return move_iterator(m_current - n); }

  constexpr auto
  operator-=(difference_type n) -> move_iterator & {
    m_current -= n;
    return *this;
  }

  [[nodiscard]] constexpr auto
  operator[](difference_type n) const -> reference
  { return std::move(m_current[n]); }

  friend constexpr auto
  swap(move_iterator &lhs, move_iterator &rhs)
  noexcept(noexcept(std::swap(lhs.m_current, rhs.m_current)))
  -> void
  { std::swap(lhs.m_current, rhs.m_current); }

private:
  Iterator m_current;
};

template<typename Iterator1, typename Iterator2> constexpr auto
operator==(const move_iterator<Iterator1> &lhs,
const move_iterator<Iterator2> &rhs) -> bool
{ return lhs.base() == rhs.base(); }

template<typename Iterator1, typename Iterator2> constexpr auto
operator!=(const move_iterator<Iterator1> &lhs,
const move_iterator<Iterator2> &rhs) -> bool
{ return !(lhs == rhs); }

template<typename Iterator1, typename Iterator2> constexpr auto
operator<(const move_iterator<Iterator1> &lhs,
const move_iterator<Iterator2> &rhs) -> bool
{ return lhs.base() < rhs.base(); }

template<typename Iterator1, typename Iterator2> constexpr auto
operator<=(const move_iterator<Iterator1> &lhs,
const move_iterator<Iterator2> &rhs) -> bool
{ return !(rhs < lhs); }

template<typename Iterator1, typename Iterator2> constexpr auto
operator>(const move_iterator<Iterator1> &lhs,
const move_iterator<Iterator2> &rhs) -> bool
{ return rhs < lhs; }

template<typename Iterator1, typename Iterator2> constexpr auto
operator>=(const move_iterator<Iterator1> &lhs,
const move_iterator<Iterator2> &rhs) -> bool
{ return !(lhs < rhs); }

template<typename Iterator1, typename Iterator2> constexpr auto
operator-(const move_iterator<Iterator1> &lhs,
const move_iterator<Iterator2> &rhs)
-> decltype(lhs.base() - rhs.base())
{ return lhs.base() - rhs.base(); }

template<typename Iterator> constexpr auto
operator+(typename move_iterator<Iterator>::difference_type n,
const move_iterator<Iterator> &it) -> move_iterator<Iterator>
{ return it + n; }

template<typename Iterator> constexpr auto
make_move_iterator(Iterator it) -> move_iterator<Iterator>
{ return move_iterator<Iterator>(it); }

template<typename Iterator> constexpr auto
make_move_iterator(move_iterator<Iterator> it) -> move_iterator<Iterator>
{ return it; }
} // namespace stl

#endif // MOVE_ITERATOR_H__
