#ifndef INSERT_ITERATOR_H__
#define INSERT_ITERATOR_H__

#include "iterator_traits.hpp"

#include <cstddef>
#include <utility>
#include <memory>

namespace stl {

template<typename Container>
class insert_iterator {
  using Iter = decltype(std::begin(std::declval<Container &>()));

protected:
  Container *m_container;
  Iter m_iter;

public:
  using iterator_category = output_iterator_tag;
  using difference_type   = std::ptrdiff_t;
  using container_type    = Container;

  constexpr
  insert_iterator(Container &c, Iter i)
  : m_container(std::addressof(c)), m_iter(i)
  { }

  constexpr auto
  operator=(const Container::value_type &v) -> insert_iterator & {
    m_iter = m_container->insert(m_iter, v);
    ++m_iter;
    return *this;
  }

  constexpr auto
  operator=(Container::value_type &&v) -> insert_iterator & {
    m_iter = m_container->insert(m_iter, std::move(v));
    ++m_iter;
    return *this;
  }

  [[nodiscard]] constexpr auto
  operator*() -> insert_iterator &
  { return *this; }

  constexpr auto
  operator++() -> insert_iterator &
  { return *this; }

  constexpr auto
  operator++(int) -> insert_iterator
  { return *this; }
};

template<typename Container> [[nodiscard]] constexpr auto
inserter(Container &c, decltype(std::begin(std::declval<Container &>())) i)
-> insert_iterator<Container>
{ return insert_iterator<Container>(c, i); }

} // stl

#endif //INSERT_ITERATOR_H__
