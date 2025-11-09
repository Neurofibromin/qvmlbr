#ifndef QVMLBR_TUPLE_H
#define QVMLBR_TUPLE_H

#include <iostream>

/*template <class Head, class... Tail> class Tuple : public Tuple<Tail...> {
private:
    Head _head;
public:
    void print(Head const& head, Tail const&... tail)
    {
        std::cout << head;
        if constexpr(sizeof...(tail) > 0)
        {
            std::cout << ", ";
            print(tail...);
        }
    }
};*/

//Flat implementation http://mitchnull.blogspot.com/2012/06/c11-tuple-implementation-details-part-1.html

//Recursive implementation based on https://stackoverflow.com/a/52208842
template<std::size_t i, typename Item>
struct TupleLeaf {
    Item value;
};

template<std::size_t i, typename... Items>
struct TupleImpl;

template<std::size_t i>
struct TupleImpl<i>{};

template<std::size_t i, typename HeadItem, typename... TailItems>
struct TupleImpl<i, HeadItem, TailItems...> :
        public TupleLeaf<i, HeadItem>, // This adds a `value` member of type HeadItem
        public TupleImpl<i + 1, TailItems...> // This recurses
{};

template<std::size_t i, typename HeadItem, typename... TailItems>
HeadItem& Get(TupleImpl<i, HeadItem, TailItems...>& tuple) {
    return tuple.TupleLeaf<i, HeadItem>::value;
}

template<typename... Items>
using Ttuple = TupleImpl<0, Items...>;


//Recursive implementation based on https://medium.com/@mortificador/implementing-std-tuple-in-c-17-3cc5c6da7277
template <std::size_t _index, typename T>
class _tuple_impl
{
public:
    _tuple_impl(T const &v)
    {
        val = v;
    }_tuple_impl(T &&v)
    {
        val = std::move(v);
    } T &get()
    {
        return val;
    }private:
    T val;
};

template <std::size_t _index, typename... types>
class tuple_recurr_base { };

template <std::size_t _index, typename L, typename... types>
class tuple_recurr_base<_index, L, types...> : public _tuple_impl<_index, typename std::remove_reference<L>::type>,
        public tuple_recurr_base<_index + 1, types...> {
public:
    template <typename CL, typename... CArgs>
    tuple_recurr_base(CL &&arg, CArgs &&... args) :
            _tuple_impl<_index, typename std::remove_reference<CL>::type>(std::forward<CL>(arg)),
            tuple_recurr_base<_index + 1, types...>(std::forward<CArgs>(args)...)
    { }
};

template <typename L, typename... types>
class tuple : public tuple_recurr_base<0, L, types...> {
public:
    template <typename... CArgs>
    tuple(CArgs &&... args) : /* Call base ctors */
        tuple_recurr_base<0, L, types...>(std::forward<CArgs>(args)...)
    { }
};

template <std::size_t index, typename L, typename... Args>
struct extract_type_at
{
    using type = typename extract_type_at<index - 1, Args...>::type;
};

template <typename L, typename... Args>
struct extract_type_at<0, L, Args...> { using type = L; };

template <std::size_t index, typename... Args>
auto &get(tuple<Args...> &t)
{ return (static_cast<_tuple_impl<index, typename extract_type_at<index, Args...>::type> &>(t)).get(); }

template <std::size_t index, typename... Args>
bool compare_tuple(tuple<Args...> &t1, tuple<Args...> &t2)
{
    if constexpr (index == 0)
        return get<0>(t1) == get<0>(t2);
    else
    {
        return get<index>(t1) == get<index>(t2) &&
        compare_tuple<index - 1>(t1, t2);
    }
}

template <typename... Args>
bool operator==(tuple<Args...> &t1, tuple<Args...> &t2)
{
    return compare_tuple<sizeof...(Args) - 1>(t1, t2);
}

template <typename... CArgs>
tuple(CArgs... args)->tuple<CArgs...>;

#endif //QVMLBR_TUPLE_H