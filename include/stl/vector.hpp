#ifndef VECTOR_H__
#define VECTOR_H__

#include <filesystem>
#include <vector>

#include "allocator_traits.hpp"
#include "basic_allocator.hpp"
#include "reverse_iterator.hpp"

namespace stl {

namespace _detail {

template<typename T>
concept _IsIter = requires(T it) {
  typename iterator_traits<T>::value_type;
  typename iterator_traits<T>::difference_type;
  typename iterator_traits<T>::reference;
  typename iterator_traits<T>::pointer;
  typename iterator_traits<T>::iterator_category;
  { *it } -> std::same_as<typename iterator_traits<T>::reference>;
  { ++it } -> std::same_as<T &>;
  { it++ };
};

}

template<typename T>
class vector_iterator {
public:
  using value_type = T;
  using difference_type = std::ptrdiff_t;
  using pointer = T *;
  using reference = T &;
  using iterator_category = random_access_iterator_tag;

  constexpr
  vector_iterator() noexcept
  : m_ptr(nullptr)
  {}

  constexpr explicit
  vector_iterator(pointer ptr) noexcept
  : m_ptr(ptr)
  {}

  constexpr auto
  base() const noexcept -> pointer
  { return m_ptr; }

  constexpr auto
  operator*() const noexcept -> reference
  { return *m_ptr; }

  constexpr auto
  operator->() const noexcept -> pointer
  { return m_ptr; }

  constexpr auto
  operator[](difference_type n) const noexcept -> reference
  { return m_ptr[n]; }

  constexpr auto
  operator++() noexcept -> vector_iterator & {
    ++m_ptr;
    return *this;
  }

  constexpr auto
  operator++(int) noexcept -> vector_iterator {
    vector_iterator tmp(*this);
    ++m_ptr;
    return tmp;
  }

  constexpr auto
  operator--() noexcept -> vector_iterator & {
    --m_ptr;
    return *this;
  }

  constexpr auto
  operator--(int) noexcept -> vector_iterator {
    vector_iterator tmp(*this);
    --m_ptr;
    return tmp;
  }

  constexpr auto
  operator+=(difference_type n) noexcept -> vector_iterator & {
    m_ptr += n;
    return *this;
  }

  constexpr auto
  operator-=(difference_type n) noexcept -> vector_iterator & {
    m_ptr -= n;
    return *this;
  }

  constexpr auto
  operator+(difference_type n) const noexcept -> vector_iterator
  { return vector_iterator(m_ptr + n); }

  constexpr auto
  operator-(difference_type n) const noexcept -> vector_iterator
  { return vector_iterator(m_ptr - n); }

  constexpr auto
  operator-(const vector_iterator &o) const noexcept
  -> difference_type
  { return m_ptr - o.m_ptr; }

  friend constexpr auto
  operator+(difference_type n, vector_iterator it) noexcept
  -> vector_iterator
  { return it + n; }

  constexpr auto
  operator<=>(const vector_iterator &) const noexcept = default;

private:
  pointer m_ptr;
};

template <typename T, typename Alloc>
struct _vector_base {
  using _t_alloc_type = allocator_traits<Alloc>::template rebind_alloc<T>;
  using pointer = allocator_traits<_t_alloc_type>::pointer;

  struct _vector_impl_data {
    pointer _m_start;
    pointer _m_finish;
    pointer _m_end_of_storage;

    constexpr
    _vector_impl_data() noexcept
    : _m_start(), _m_finish(), _m_end_of_storage()
    { }

    constexpr
    _vector_impl_data(_vector_impl_data &&o) noexcept
    : _m_start(o._m_start), _m_finish(o._m_finish),
    _m_end_of_storage(o._m_end_of_storage)
    { o._m_start = o._m_finish = o._m_end_of_storage = pointer(); }

    constexpr auto
    _m_copy_data(const _vector_impl_data &o) noexcept -> void {
      _m_start = o._m_start;
      _m_finish = o._m_finish;
      _m_end_of_storage = o._m_end_of_storage;
    }

    constexpr auto
    _m_swap_data(_vector_impl_data &o) -> void {
      _vector_impl_data tmp;
      tmp._m_copy_data(*this);
      _m_copy_data(o);
      o._m_copy_data(tmp);
    }
  };

  struct _vector_impl : _t_alloc_type, _vector_impl_data {
    constexpr
    _vector_impl()
    noexcept(std::is_nothrow_default_constructible_v<_t_alloc_type>)
    : _t_alloc_type()
    { }

    constexpr
    _vector_impl(const _t_alloc_type &a) noexcept
    : _t_alloc_type(a)
    { }

    constexpr
    _vector_impl(_vector_impl &&o) noexcept
    : _t_alloc_type(std::move(o)), _vector_impl_data(std::move(o))
    { }

    constexpr
    _vector_impl(_t_alloc_type &&a) noexcept
    : _t_alloc_type(std::move(a))
    { }

    constexpr
    _vector_impl(_t_alloc_type &&a, _vector_impl &&i) noexcept
    : _t_alloc_type(std::move(a)), _vector_impl_data(std::move(i))
    { }
  };

  using allocator_type = Alloc;

  constexpr auto
  _m_get_t_alloc() noexcept -> _t_alloc_type &
  { return this->_m_impl; }

  constexpr auto
  _m_get_t_alloc() const noexcept -> const _t_alloc_type &
  { return this->_m_impl; }

  constexpr auto
  get_allocator() const noexcept -> allocator_type
  { return allocator_type(_m_get_t_alloc()); }

  _vector_base() = default;

  constexpr
  _vector_base(const allocator_type &a) noexcept
  : _m_impl(a) { }

  constexpr
  _vector_base(std::size_t n)
  : _m_impl()
  { _m_create_storage(n); }

  constexpr
  _vector_base(std::size_t n, const allocator_type &a)
  : _m_impl(a)
  { _m_create_storage(n); }

  _vector_base(_vector_base &&) = default;

  constexpr
  _vector_base(_t_alloc_type &&a) noexcept
  : _m_impl(std::move(a)) { }

  constexpr
  _vector_base(_vector_base &&o, const _t_alloc_type &a)
  : _m_impl(a) {
    if (o.get_allocator() == a)
      _m_impl._m_swap_data(o._m_impl);
    else {
      std::size_t n = o._m_impl._m_finish - o._m_impl._m_start;
      _m_create_storage(n);
    }
  }

  constexpr
  _vector_base(const _t_alloc_type &a, _vector_base &&o)
  : _m_impl(_t_alloc_type(a), std::move(o._m_impl)) { }

  constexpr
  ~_vector_base() noexcept {
    _m_deallocate(_m_impl._m_start,
    _m_impl._m_end_of_storage - _m_impl._m_start);
  }

  _vector_impl _m_impl;

  constexpr auto
  _m_allocate(std::size_t n) -> pointer {
    using _traits = allocator_traits<_t_alloc_type>;
    return (n != 0) ? _traits::allocate(_m_impl, n) : pointer();
  }

  constexpr auto
  _m_deallocate(pointer p, std::size_t n) -> void {
    using _traits = allocator_traits<_t_alloc_type>;
    if (p)
      _traits::deallocate(_m_impl, p, n);
  }

protected:
  constexpr auto
  _m_create_storage(std::size_t n) -> void {
    _m_impl._m_start = _m_allocate(n);
    _m_impl._m_finish = _m_impl._m_start;
    _m_impl._m_end_of_storage = _m_impl._m_start + n;
  }
};

template <typename T, typename Alloc = basic_allocator<T>>
class vector : protected _vector_base<T, Alloc> {
  static_assert(std::is_same_v<std::remove_cv_t<T>, T>,
  "Vector must have non-const and non-volatile elements");

  static_assert(std::is_same_v<typename Alloc::value_type, T>,
  "Vector must have the same value_type as its allocator");

  using _base = _vector_base<T, Alloc>;
  using _t_alloc_type = _base::_t_alloc_type;
  using _alloc_traits = allocator_traits<_t_alloc_type>;

public:
  using value_type = T;
  using pointer = _base::pointer;
  using const_pointer = _alloc_traits::const_pointer;
  using reference = _alloc_traits::reference;
  using const_reference = _alloc_traits::const_reference;
  using iterator = vector_iterator<pointer>;
  using const_iterator = vector_iterator<const_pointer>;
  using reverse_iterator = stl::reverse_iterator<iterator>;
  using const_reverse_iterator = stl::reverse_iterator<const_iterator>;
  using size_type = std::size_t;
  using difference_type = std::ptrdiff_t;
  using allocator_type = Alloc;

protected:
  using _base::_m_allocate;
  using _base::_m_deallocate;
  using _base::_m_impl;
  using _base::_m_get_t_alloc_type;

public:
  vector() = default;

  constexpr
  vector(const allocator_type &a) noexcept
  : _base(a) { }

  constexpr
  vector(size_type n, const allocator_type &a = allocator_type())
  : _base(_s_check_init_len(n, a), a)
  { _m_default_initialize(n); }

  constexpr
  vector(size_type n, const value_type &v,
  const allocator_type &a = allocator_type())
  : _base(_s_check_init_len(n, a), a)
  { _m_fill_initialize(n, v); }

  constexpr
  vector(const vector &o)
  : _base(o.size(),
  _alloc_traits::select_on_container_copy_construction(o._m_get_t_alloc())) {
    _m_impl._m_finish = uninitialized_copy_a(o.begin(), o.end(),
    _m_impl._m_start, this->_m_get_t_alloc());
  }

  vector(vector &&) noexcept = default;

  constexpr
  vector(const vector &x, const std::type_identity_t<allocator_type> &a)
  : _base(x.size(), a) {
    this->_m_impl._m_finish =
    uninitialized_copy_a(x.begin(), x.end(),
    this->_m_impl._m_start, this->_m_get_t_alloc());
  }

private:
  constexpr
  vector(vector &&rv, const allocator_type& m, std::true_type) noexcept
  : _base(m, std::move(rv))
  { }

  constexpr
  vector(vector &&rv, const allocator_type &m, std::false_type)
  : _base(m) {
    if (rv.get_allocator() == m)
      this->_m_impl._m_swap_data(rv._m_impl);
    else if (!rv.empty()) {
      this->_m_create_storage(rv.size());
      this->_M_impl._M_finish =
      uninitialized_move_a(rv.begin(), rv.end(), this->_m_impl._m_start,
      this->_m_get_t_alloc());
      rv.clear();
    }
  }

public:
  constexpr
  vector(vector &&rv, const std::type_identity_t<allocator_type> &m)
  noexcept(noexcept(
  vector(std::declval<vector &&>(), std::declval<const allocator_type &>(),
  std::declval<typename _alloc_traits::is_always_equal>())))
  : vector(std::move(rv), m, typename _alloc_traits::is_always_equal{})
  { }

  template<_detail::_IsIter InputIt> constexpr
  vector(InputIt first, InputIt last,
  const allocator_type &a = allocator_type())
  : _base(a) {
    _m_range_initialize(first, last,
    iterator_traits<InputIt>::iterator_category());
  }

  constexpr
  ~vector() noexcept {
    _detail::_destroy(this->_m_impl._m_start, this->_m_impl._m_finish,
    this->_m_get_t_alloc());
  }

  constexpr auto
  operator=(const vector &x) -> vector & {
    if (std::addressof(x) != this) {
      if (_alloc_traits::propagate_on_container_copy_assignment::value) {
        if (!_alloc_traits::is_always_equal::value
        && this->_m_get_t_alloc() != x._m_get_t_alloc()) {
          this->clear();
          this->_m_deallocate(this->_m_impl._m_start,
          this->_m_impl._m_end_of_storage - this->_m_impl._m_start);
          this->_m_impl._m_start = nullptr;
          this->_m_impl._m_finish = nullptr;
          this->_m_impl._m_end_of_storage = nullptr;
        }
        this->_m_get_t_alloc() = x._m_get_t_alloc();
      }
      const size_type xlen = x.size();
      if (xlen > capacity()) {
        pointer tmp = _m_allocate_and_copy(xlen, x.begin(), x.end());
        _detail::_destroy(this->_m_impl._m_start, this->_m_impl._m_finish,
        this->_m_get_t_alloc());
        _m_deallocate(this->_m_impl._m_start,
        this->_m_impl._m_end_of_storage - this->_m_impl._m_start);
        this->_m_impl._m_start = tmp;
        this->_m_impl._m_end_of_storage =
        this->_m_impl._m_start + xlen;
      }
      else if (size() >= xlen) {
        _detail::_destroy(std::copy(x.begin(), x.end(), begin()),
        end(), this->_m_get_t_alloc());
      }
      else {
        std::copy(x._m_impl._m_start, x._m_impl._m_start + size(),
        this->_m_impl._m_start);
        uninitialized_copy_a(x._m_impl._m_start + size(),
        x._m_impl._m_finish, this->_m_impl._m_finish,
        this->_m_get_t_alloc());
      }
        this->_m_impl._m_finish = this->_m_impl._m_start + xlen;
    }
    return *this;
  }

  constexpr auto
  operator=(vector &&o)
  noexcept(_alloc_traits::propagate_on_container_copy_assignment::value
  || _alloc_traits::is_always_equal::value) -> vector & {
    constexpr bool move_storage =
    _alloc_traits::propagate_on_container_move_assignment::value
    || _alloc_traits::is_always_equal::value;
    _m_move_assign(std::move(o), std::bool_constant<move_storage>());
    return *this;
  }

  constexpr auto
  assign(const size_type n, const value_type &v) -> void {
    if (n > capacity()) {
      vector tmp(n, v, this->_m_get_t_alloc());
      tmp._m_impl._m_swap_data(this->_m_impl);
    }
    else if (n > size()) {
      std::fill(begin(), end());
      const size_type add = n - size();
      this->_m_impl._m_finish =
      uninitialized_fill_n_a(this->_m_impl._m_finish,
      add, v, this->_m_get_t_alloc());
    }
    else
      _m_erase_at_end(std::fill_n(this->_m_impl._m_start, n, v));
  }

  template <typename InputIt>
  constexpr auto
  assign(InputIt first, InputIt last) -> void
  { _m_assign_aux(first, last); }

  [[nodiscard]] constexpr auto
  begin() noexcept -> iterator
  { return iterator(this->_m_impl._m_start); }

  [[nodiscard]] constexpr auto
  begin() const noexcept -> const_iterator
  { return const_iterator(this->_m_impl._m_start); }

  [[nodiscard]] constexpr auto
  end() noexcept -> iterator
  { return iterator(this->_m_impl._m_finish); }

  [[nodiscard]] constexpr auto
  end() const noexcept -> const_iterator
  { return const_iterator(this->_m_impl._m_finish); }

  [[nodiscard]] constexpr auto
  rbegin() noexcept -> reverse_iterator
  { return reverse_iterator(end()); }

  [[nodiscard]] constexpr auto
  rbegin() const noexcept -> const_reverse_iterator
  { return const_reverse_iterator(end()); }

  [[nodiscard]] constexpr auto
  rend() noexcept -> reverse_iterator
  { return reverse_iterator(this->_m_impl._m_start); }

  [[nodiscard]] constexpr auto
  rend() const noexcept -> const_reverse_iterator
  { return const_reverse_iterator(this->_m_impl._m_start); }

  [[__nodiscard__]] constexpr auto
  cbegin() const noexcept -> const_iterator
  { return const_iterator(this->_m_impl._m_start); }

  [[__nodiscard__]] constexpr auto
  cend() const noexcept -> const_iterator
  { return const_iterator(this->_m_impl._m_finish); }

  [[__nodiscard__]] constexpr auto
  crbegin() const noexcept -> const_reverse_iterator
  { return const_reverse_iterator(end()); }

  [[__nodiscard__]] constexpr auto
  crend() const noexcept -> const_reverse_iterator
  { return const_reverse_iterator(begin()); }

  [[nodiscard]] constexpr auto
  size() -> size_type
  { return size_type(this->_m_impl._m_finish - this->_m_impl._m_start); }

  [[nodiscard]] constexpr auto
  max_size() -> size_type {
    return std::min(std::numeric_limits<ptrdiff_t>::max()
    / sizeof(value_type),
    _alloc_traits::max_size(this->_m_get_t_alloc()) / sizeof(value_type));
  }

  constexpr auto
  resize(size_type new_size) -> void {
    if (new_size > size()) {
      const size_type n = new_size - size();
      if (n != 0) {
        const size_type osize = size();
        size_type navail = size_type(_m_impl._m_end_of_storage
        - _m_impl._m_finish);
        if (navail >= n) {
          _m_impl._m_finish = uninitialized_default_n_a(_m_impl._m_start, n,
          this->_m_get_t_alloc());
        }
        else {
          pointer ostart = _m_impl._m_start;
          pointer ofinish = _m_impl._m_finish;
          if (max_size() - size() < n)
            throw std::bad_alloc();
          const size_type len = size() + std::max(size(), n);
          len = len > max_size() ? max_size() : len;
          pointer new_start(this->_m_allocate(len));
          try {
            uninitialized_default_n_a(new_start + osize, n,
            this->_m_get_t_alloc());
          } catch (...) {
            this->_m_deallocate(new_start, len);
            throw;
          }
          _s_relocate(ostart, ofinish, new_start);
          this->_m_deallocate(ostart, this->_m_impl._m_end_of_storage
          - ostart);
          this->_m_impl._m_finish = new_start + osize + n;
          this->_m_impl._m_end_of_storage = new_start + len;
        }
      }
    }
    else if (new_size < size())
      _m_erase_at_end(this->_m_impl._m_start + new_size);
  }

  constexpr auto
  resize(size_type new_size, const value_type& x) -> void{
    if (new_size < size())
      _m_erase_at_end(this->_m_impl._m_start + new_size);
    else
      insert(end(), new_size - size(), x);
  }










protected:
  static constexpr auto
  _s_check_init_len(size_type n, allocator_type &a) -> size_type {
    const size_t max_size = std::min(
    std::numeric_limits<ptrdiff_t>::max() / sizeof(value_type),
    _alloc_traits::max_size(a) / sizeof(value_type));
    if (n > max_size)
      throw std::bad_alloc();
    return n;
  }

  constexpr auto
  _m_default_initialize(const size_type n) -> void {
    _m_impl._m_finish = uninitialized_default_n_a(_m_impl._m_start, n,
    this->_m_get_t_alloc());
  }

  template<typename ForwardIt> constexpr auto
  _m_allocate_and_copy(size_type n, ForwardIt first, ForwardIt last)
  -> pointer {
    pointer result = this->_m_allocate(n);
    try {
      uninitialized_copy_a(first, last, result, this->_m_get_t_alloc());
      return result;
    } catch(...) {
      _m_deallocate(result, n);
      throw;
    }
  }

private:
  constexpr auto
  _m_fill_initialize(const size_type n, const value_type &v) -> void {
    _m_impl._m_finish =
    uninitialized_fill_n_a(_m_impl._m_start, n, v, this->_m_get_t_alloc());
  }

  template<typename InputIt> constexpr auto
  _m_range_initialize(InputIt first, InputIt last,
  std::input_iterator_tag) -> void {
    try {
      for (; first != last; ++first)
        emplace_back(*first);
    } catch(...) {
      clear();
      throw;
    }
  }

  template<typename ForwardIt> constexpr auto
  _m_range_initialize(ForwardIt first, ForwardIt last,
  std::forward_iterator_tag) -> void {
    const size_type n = std::distance(first, last);
    this->_m_impl._m_start
    = this->_m_allocate(_s_check_init_len(n, this->_m_get_t_alloc()));
    this->_m_impl._m_end_of_storage = this->_m_impl._m_start + n;
    this->_m_impl._m_finish = uninitialized_copy_a(first, last,
    this->_M_impl._M_start, this->_m_get_t_alloc());
  }

  constexpr auto
  _m_move_assign(vector &&x, std::true_type) noexcept -> void {
    vector tmp(this->get_allocator());
    this->_m_impl._m_swap_data(x._m_impl);
    tmp._m_impl._m_swap_data(x._m_impl);
    this->_m_get_t_alloc() = std::move(x._m_get_t_alloc());
  }

  constexpr auto
  _m_move_assign(vector &&x, std::false_type) -> void {
    if (x._m_get_t_alloc() == this->_m_get_t_alloc())
      _m_move_assign(std::move(x), std::true_type());
    else {
      this->_m_assign_aux(std::make_move_iterator(x.begin()),
      make_move_iterator(x.end()));
      x.clear();
    }
  }

  template<typename InputIt> constexpr auto
  _m_assign_aux(InputIt first, InputIt last) -> void {
    pointer cur(this->_m_impl._m_start);
    for (; first != last && cur != this->_m_impl._m_finish;
    ++cur, (void)++first)
      *cur = *first;
    if (first == last)
      _m_erase_at_end(cur);
    else
      _m_range_insert(end(), first, last);
  }

  constexpr auto
  _m_erase_at_end(pointer pos) noexcept -> void {
    if (size_type n = this->_m_impl._m_finish - pos) {
      _detail::_destroy(pos, this->_m_impl._m_finish,
      this->_m_get_t_alloc());
      this->_m_impl._m_finish = pos;
    }
  }

  template<typename InputIt> constexpr auto
  _m_range_insert(iterator pos, InputIt first, InputIt last) -> void {
    if (pos == end()) {
      for (; first != last; ++first)
        insert(end(), *first);
    }
    else if (first != last) {
      vector tmp(first, last, this->_m_get_t_alloc());
      insert(pos, make_move_iterator(tmp.begin()),
      make_move_iterator(tmp.end()));
    }
  }

  template<typename ForwardIt> auto
  _s_relocate(ForwardIt first, ForwardIt last, ForwardIt result)
  -> ForwardIt {
    using ValueType = iterator_traits<ForwardIt>::value_type;
    ForwardIt cur = result;
    try {
      for (; first != last; ++first, (void)++cur)
        _alloc_traits::construct(this->_m_get_t_alloc(),
        std::addressof(*cur), std::move(*first));
        _alloc_traits::destroy(this->_m_get_t_alloc(),
        std::addressof(*first));
    } catch (...) {
      for (; result != cur; ++result)
        _alloc_traits::destroy(this->_m_get_t_alloc(),
        std::addressof(*result));
      throw;
    }
    return cur;
  }

};

} // stl

#endif //VECTOR_H__
