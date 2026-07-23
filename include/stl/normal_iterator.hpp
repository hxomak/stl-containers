#ifndef NORMAL_ITERATOR_H__
#define NORMAL_ITERATOR_H__

#include "iterator_traits.hpp"

namespace stl {

template<typename Iterator, typename Container>
class _normal_iterator {
protected:
  Iterator _m_current;

  using _it_traits = iterator_traits<Iterator>;

  template<typename Iter>
  constexpr static auto _is_convertible_from
  = std::is_convertible_v<Iter, Iterator>;

public:
  using iterator_type = Iterator;
  using iterator_category = _it_traits::iterator_category;
  using value_type = _it_traits::value_type;
  using difference_type = _it_traits::difference_type;
  using reference = _it_traits::reference;
  using pointer = _it_traits::pointer;

  constexpr
  _normal_iterator() noexcept
  : _m_current(Iterator()) { }

  explicit constexpr
  _normal_iterator(const Iterator &_i) noexcept
  : _m_current(_i) { }

  template<typename Iter> constexpr
  _normal_iterator(const _normal_iterator<Iter, Container>& _i) noexcept
  requires _is_convertible_from<Iter>
  : _m_current(_i.base()) { }

  constexpr auto
  operator*() const noexcept -> reference
  { return *_m_current; }

  constexpr auto
  operator->() const noexcept -> pointer
  { return _m_current; }

  constexpr auto
  operator++() noexcept -> _normal_iterator & {
    ++_m_current;
    return *this;
  }

  constexpr auto
  operator++(int) noexcept -> _normal_iterator
  { return _normal_iterator(_m_current++); }

  constexpr auto
  operator--() noexcept -> _normal_iterator & {
    --_m_current;
    return *this;
  }

  constexpr auto
  operator--(int) noexcept -> _normal_iterator
  { return _normal_iterator(_m_current--); }

  constexpr auto
  operator[](difference_type n) const noexcept -> reference
  { return _m_current[n]; }

  constexpr auto
  operator+=(difference_type n) noexcept -> _normal_iterator & {
    _m_current += n;
    return *this;
  }

  constexpr auto
  operator+(difference_type n) const noexcept -> _normal_iterator
  { return _normal_iterator(_m_current + n); }

  constexpr auto
  operator-=(difference_type n) noexcept -> _normal_iterator & {
    _m_current -= n;
    return *this;
  }

  constexpr auto
  operator-(difference_type n) const noexcept -> _normal_iterator
  { return _normal_iterator(_m_current - n); }

  constexpr auto
  base() const noexcept -> const Iterator &
  { return _m_current; }
};

template<typename Iterator, typename Container>
[[nodiscard]] constexpr auto
operator==(const _normal_iterator<Iterator, Container> &lhs,
const _normal_iterator<Iterator, Container> &rhs)
noexcept(noexcept(lhs.base() == rhs.base())) -> bool
requires requires { { lhs.base() == rhs.base() }
-> std::convertible_to<bool>; }
{ return lhs.base() == rhs.base(); }

template<typename Iterator, typename Container>
[[nodiscard]] constexpr auto
operator<=>(const _normal_iterator<Iterator, Container> &lhs,
const _normal_iterator<Iterator, Container> &rhs)
noexcept(noexcept(std::__detail::__synth3way(lhs.base(), rhs.base())))
-> std::__detail::__synth3way_t<Iterator>
{ return std::__detail::__synth3way(lhs.base(), rhs.base()); }

} // stl

#endif //NORMAL_ITERATOR_H__
