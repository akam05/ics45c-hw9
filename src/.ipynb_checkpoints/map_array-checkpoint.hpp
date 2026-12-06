#ifndef MAP_ARRAY_HPP
#define MAP_ARRAY_HPP

#include <algorithm>
#include <iterator>
#include <ranges>
#include <utility>
#include <vector>

template <typename Key, typename Value>
class MapArray {
public:
    class ArrayIterator {
    public:
        // Iterator traits:
        using iterator_category = std::random_access_iterator_tag;
        using value_type = std::pair<Key, Value>;
        using difference_type = std::ptrdiff_t;
        using pointer = value_type*;
        using reference = value_type&;

        explicit ArrayIterator(std::pair<Key, Value>* ptr = nullptr) : ptr{ptr}
        {}

        ArrayIterator& operator++();
        ArrayIterator& operator--();
        ArrayIterator operator++(int);
        ArrayIterator operator--(int);

        ArrayIterator& operator+=(difference_type d);
        ArrayIterator& operator-=(difference_type d);

        friend ArrayIterator operator+(ArrayIterator it, difference_type d);
        friend ArrayIterator operator+(difference_type d, ArrayIterator it);
        friend ArrayIterator operator-(ArrayIterator it, difference_type d);
        friend ArrayIterator operator-(difference_type lhs, ArrayIterator rhs);

        auto operator<=>(const ArrayIterator& other) const = default;

        std::pair<Key, Value>& operator*() const;
        std::pair<Key, Value>* operator->() const;
        std::pair<Key, Value>& operator[](difference_type d) const;
    private:
        std::pair<Key, Value>* ptr:
    };

    // Container traits:
    using value_type = std::pair<Key, Value>;
    using iterator = ArrayIterator;
    // Normally there would also be a const_iterator

    ArrayIterator begin();
    ArrayIterator end();

    // returns a reference to the value for key, inserting a
    // value-itialized value in sorted position if the key is not here yet
    Value& operator[](const Key& key);
private:
    std::vector<std::pair<Key, Value>> data;
};

#endif