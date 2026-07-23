#ifndef ARRAY_H__
#define ARRAY_H__

#include "reverse_iterator.hpp"

#include <cstdlib>
#include <algorithm>
#include <type_traits>
#include <cstddef>
#include <stdexcept>

namespace stl {

template <typename T, std::size_t N>
class _array_traits {
public:
  using _type = T[N];

  constexpr static bool _is_swappable = std::is_swappable_v<T>;
  constexpr static bool _is_nothrow_swappable =
  std::is_nothrow_swappable_v<T>;
};

template <typename T>
class _array_traits<T, 0> {
public:
  struct _type {
    [[noreturn]] auto
    operator[](std::size_t) const noexcept
    { abort(); }

    constexpr
    operator T*() const noexcept
    { return nullptr; }
  };

  constexpr static bool _is_swappable = true;
  constexpr static bool _is_nothrow_swappable = true;
};

template<typename T, std::size_t N>
class array {
public:
	using value_type             = T;
	using pointer                = T *;
	using const_pointer          = const T *;
	using reference              = T &;
	using const_reference        = const T &;
	using iterator               = T *;
	using const_iterator         = const T *;
	using reverse_iterator       = reverse_iterator<iterator>;
	using const_reverse_iterator = stl::reverse_iterator<const_iterator>;
	using size_type              = std::size_t;
	using difference_type        = std::ptrdiff_t;

	constexpr auto
	at(const size_type pos) -> reference {
		_m_check_ranges(pos);
		return m_data[pos];
	}

	constexpr auto
	at(const size_type pos) const -> const_reference {
		_m_check_ranges(pos);
		return m_data[pos];
	}

	constexpr auto
	operator[](const size_type pos) noexcept -> reference
	{ return m_data[pos]; }

	constexpr auto
	operator[](const size_type pos) const noexcept -> const_reference
	{ return m_data[pos]; }

	constexpr auto
	front() noexcept -> reference
	{ return m_data[0]; }

	constexpr auto
	front() const noexcept -> const_reference
	{ return m_data[0]; }

	constexpr auto
	back() noexcept -> reference
	{ return m_data[N - 1]; }

	constexpr auto
	back() const noexcept -> const_reference
	{ return m_data[N - 1]; }

	constexpr auto
	data() noexcept -> pointer
	{ return m_data; }

	constexpr auto
	data() const noexcept -> const_pointer
	{ return m_data; }

	constexpr
	iterator
	begin() noexcept
	{ return iterator(m_data); }

	constexpr auto
	begin() const noexcept -> const_iterator
	{ return const_iterator(m_data); }

	constexpr auto
	end() noexcept -> iterator
	{ return iterator(m_data + N); }

	constexpr auto
	end() const noexcept -> const_iterator
	{ return const_iterator(m_data + N); }

	constexpr auto
	cbegin() const noexcept -> const_iterator
	{ return const_iterator(m_data); }

	constexpr auto
	cend() const noexcept -> const_iterator
	{ return const_iterator(m_data + N); }

	constexpr auto
	rbegin() noexcept -> reverse_iterator
	{ return reverse_iterator(end()); }

	constexpr auto
	rbegin() const noexcept -> const_reverse_iterator
	{ return const_reverse_iterator(end()); }

	constexpr auto
	rend() noexcept -> reverse_iterator
	{ return reverse_iterator(begin()); }

	constexpr auto
	rend() const noexcept -> const_reverse_iterator
	{ return const_reverse_iterator(begin()); }

	constexpr auto
	crbegin() const noexcept -> const_reverse_iterator
	{ return const_reverse_iterator(end()); }

	constexpr auto
	crend() const noexcept -> const_reverse_iterator
	{ return const_reverse_iterator(begin()); }

  [[nodiscard]] constexpr auto
	empty() const noexcept -> bool
	{ return N == 0; }

	[[nodiscard]] constexpr auto
	size() const noexcept -> 	size_type
	{ return N; }

	[[nodiscard]] constexpr auto
	max_size() const noexcept -> size_type
	{ return N; }

	constexpr auto
	fill(const T &v) -> void
	{ std::fill_n(begin(), size(), v); }

	constexpr auto
	swap(array &o) noexcept(_array_traits<T, N>::_is_nothrow_swappable)
  -> void {
	  for (size_type i = 0; i < N; ++i)
	    std::swap(m_data[i], o.m_data[i]);
	}

  _array_traits<T, N>::_type m_data;

private:
	constexpr auto
	_m_check_ranges(const size_type pos) const -> void {
		if (pos >= N)
			throw std::out_of_range("array: index out of range");
	}
};

template <typename T, typename... U>
array(T, U...) -> array<std::enable_if_t<(std::is_same_v<T, U> && ...), T>,
sizeof...(U) + 1>;

template <typename T, std::size_t N> [[nodiscard]] constexpr auto
operator==(const array<T, N> &l, const array<T, N> &r) -> bool
{ return std::equal(l.begin(), l.end(), r.begin()); }

template <typename T, std::size_t N> [[nodiscard]] constexpr auto
operator<=>(const array<T, N> &l, const array<T, N> &r)
-> decltype(auto) {
  for (size_t i = 0; i < N; ++i) {
    if (auto cmp = l.m_data[i] <=> r.m_data[i]; cmp != 0)
      return cmp;
  }
  return decltype(l[0] <=> r[0])::equal;
}

template <typename T, std::size_t N> auto
swap(array<T, N> &l, array<T, N> &r) noexcept(noexcept(l.swap(r))) -> void
requires _array_traits<T, N>::_is_swappable
{ l.swap(r); }

} // stl

#endif //ARRAY_H__
