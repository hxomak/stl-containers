#ifndef REVERSE_ITERATOR_H__
#define REVERSE_ITERATOR_H__

#include "iterator_traits.hpp"

#include <concepts>

namespace stl {

template<typename Iterator>
class reverse_iterator {
  template<typename Iter>
  static constexpr bool _convertible = !std::is_same_v<Iter, Iterator>
  && std::convertible_to<const Iter&, Iterator>;

  template <typename> friend class reverse_iterator;

public:
  using iterator_type = Iterator;
  using iterator_category
  = iterator_traits<Iterator>::iterator_category;
  using value_type
  =	iterator_traits<Iterator>::value_type;
  using difference_type
  =	iterator_traits<Iterator>::difference_type;
  using pointer
  =	iterator_traits<Iterator>::pointer;
  using reference
  =	iterator_traits<Iterator>::reference;

  constexpr
  reverse_iterator() noexcept(noexcept(Iterator()))
  : m_current()
  { }

  constexpr
  reverse_iterator(const iterator_type &it)
  noexcept(noexcept(Iterator(it)))
  : m_current(it)
  { }

  template<typename Iter> requires _convertible<Iter> explicit constexpr
  reverse_iterator(const reverse_iterator<Iter> &o)
  noexcept(noexcept(Iterator(o.m_current)))
  : m_current(o.m_current)
  { }

  auto
  operator=(const reverse_iterator &) -> reverse_iterator & = default;

  template<typename Iter> constexpr auto
  operator=(const reverse_iterator<Iter> &o)
  noexcept(noexcept(m_current = o.m_current)) -> reverse_iterator &
  requires _convertible<Iter>
  && std::assignable_from<Iterator &, const Iter &> {
    m_current = o.m_current;
    return *this;
  }

  [[nodiscard]] constexpr auto
  base() const noexcept(noexcept(Iterator(m_current))) -> iterator_type
  { return m_current; }

  [[nodiscard]] constexpr auto
  operator*() const -> reference {
    Iterator tmp = m_current;
    return *--tmp;
  }

  [[nodiscard]] constexpr auto
  operator->() const -> pointer
  requires std::is_pointer_v<Iterator>
  || requires(const Iterator i) { i.operator->(); }
  {
    Iterator tmp = m_current;
    --tmp;
    if constexpr (std::is_pointer_v<Iterator>)
      return tmp;
    return tmp.operator->();
  }

  [[nodiscard]] constexpr auto
  operator[](difference_type n) const -> reference
  { return *(*this + n);	}

  constexpr auto
  operator++() -> reverse_iterator & {
    --m_current;
    return *this;
  }

  constexpr auto
  operator++(int) -> reverse_iterator {
    reverse_iterator tmp = *this;
    --m_current;
    return tmp;
  }

  constexpr auto
  operator--() -> reverse_iterator & {
    ++m_current;
    return *this;
  }

  constexpr auto
  operator--(int) -> reverse_iterator {
    reverse_iterator tmp = *this;
    ++m_current;
    return tmp;
  }

  constexpr auto
  operator+(difference_type n) const -> reverse_iterator
  { return reverse_iterator(m_current - n); }

  constexpr auto
  operator-(difference_type n) const -> reverse_iterator
  { return reverse_iterator(m_current + n); }

  constexpr auto
  operator+=(difference_type n) -> reverse_iterator & {
    m_current -= n;
    return *this;
  }

  constexpr auto
  operator-=(difference_type n) -> reverse_iterator & {
    m_current += n;
    return *this;
  }

private:
  Iterator m_current;
};

template<typename Iterator1, typename Iterator2> auto
operator==(const reverse_iterator<Iterator1> &_lhs,
const reverse_iterator<Iterator2> &_rhs) -> bool
{ return _lhs.base() == _rhs.base(); }

template<typename Iterator1, typename Iterator2> auto
operator!=(const reverse_iterator<Iterator1> &_lhs,
const reverse_iterator<Iterator2> &_rhs) -> bool
{ return !(_lhs.base() == _rhs.base()); }

template<typename Iterator1, typename Iterator2> auto
operator<(const reverse_iterator<Iterator1> &_lhs,
const reverse_iterator<Iterator2> &_rhs) -> bool
{ return _lhs.base() > _rhs.base(); }

template<typename Iterator1, typename Iterator2> auto
operator>(const reverse_iterator<Iterator1> &_lhs,
const reverse_iterator<Iterator2> &_rhs) -> bool
{ return _lhs.base() < _rhs.base(); }

template<typename Iterator1, typename Iterator2> auto
operator<=(const reverse_iterator<Iterator1> &_lhs,
const reverse_iterator<Iterator2> &_rhs) -> bool
{ return _lhs.base() >= _rhs.base(); }

template<typename Iterator1, typename Iterator2> auto
operator>=(const reverse_iterator<Iterator1> &_lhs,
const reverse_iterator<Iterator2> &_rhs) -> bool
{ return _lhs.base() <= _rhs.base(); }

template<typename Iterator1, typename Iterator2> auto
operator-(const reverse_iterator<Iterator1> &_lhs,
const reverse_iterator<Iterator2> &_rhs)
-> decltype(_rhs.base() - _lhs.base())
{ return _rhs.base() - _lhs.base(); }

template<typename Iterator> auto
operator+(typename reverse_iterator<Iterator>::difference_type _n,
const reverse_iterator<Iterator> &_it) -> reverse_iterator<Iterator>
{ return reverse_iterator<Iterator>(_it.base() - _n); }

template<typename Iterator>
[[__nodiscard__]] constexpr auto
make_reverse_iterator(Iterator i) -> reverse_iterator<Iterator>
{ return reverse_iterator<Iterator>(i); }

} // stl

#endif //REVERSE_ITERATOR_H__
