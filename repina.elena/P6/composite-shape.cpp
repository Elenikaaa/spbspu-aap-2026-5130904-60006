#include "composite-shape.hpp"
#include <cstddef>
#include "shape.hpp"
#include <cstddef>
#include <stdexcept>
namespace repina {
    std::size_t CompositeShape::size() const {
        return length;
    }
    bool CompositeShape::empty() const {
        if (length == 0) {
            return true;
        }
        return false;
    }
    Shape& CompositeShape::get(std::size_t index) {
        return *arr[index];
    }
    const Shape& CompositeShape::get(std::size_t index) const {
        return *arr[index];
    }
    Shape& CompositeShape::at(std::size_t index) {
        if (index >= length) {
            throw std::out_of_range("Index out of bounds");
        }
        return get(index);
    }
    const Shape& CompositeShape::at(std::size_t index) const {
        if (index >= length) {
            throw std::out_of_range("Index out of bounds");
        }
        return get(index);
    }
    Shape& CompositeShape::first() {
        return at(0);
    }
    Shape& CompositeShape::last() {
        return at(length - 1);
    }
    const Shape& CompositeShape::first() const {
        return at(0);
    }
    const Shape& CompositeShape::last() const {
        return at(length - 1);
    }
    void CompositeShape::append(Shape* shape) {
        Shape ** res = new Shape *[length + 1];
        for (std::size_t i=0; i<length; i++) {
            res[i] = arr[i];
        }
        res[length] = shape;
        length++;
        delete [] arr;
        arr = res;
    }
    void CompositeShape::preappend(Shape* shape) {
        Shape ** res = new Shape *[length + 1];
        res[0] = shape;
        length++;
        for (std::size_t i=1; i<length; i++) {
            res[i] = arr[i-1];
        }
        delete [] arr;
        arr = res;
    }
    void CompositeShape::add(Shape* shape, std::size_t index) {
        if (index > length) {
            throw std::out_of_range("Index out of bounds");
        }
        Shape ** res = new Shape *[length + 1];
        length++;
        for (std::size_t i=0; i<index; i++) {
            res[i] = arr[i];
        }
        res[index] = shape;
        for (std::size_t i=index+1; i<length; i++) {
            res[i] = arr[i-1];
        }
        delete [] arr;
        arr = res;
    }
    void CompositeShape::remove(std::size_t index) {
        if (index >= length) {
            throw std::out_of_range("Index out of bounds");
        }
        if (length == 1) {
            delete arr[index];
            delete [] arr;
            length--;
            arr = nullptr;
            return;
        }
        Shape ** res = new Shape *[length - 1];
        for (std::size_t i=0; i<index; i++) {
            res[i] = arr[i];
        }
        for (std::size_t i=index; i<length-1; i++) {
            res[i] = arr[i+1];
        }
        length--;
        delete arr[index];
        delete [] arr;
        arr = res;
    }
    void CompositeShape::dropFirst() {
        remove(0);
    }
    void CompositeShape::dropLast() {
        remove(length - 1);
    }
    void CompositeShape::clear() {
        for (std::size_t i = 0; i < length; i++) {
            delete arr[i];
        }
        delete [] arr;
        arr = nullptr;
        length = 0;
    }
    CompositeShape::~CompositeShape() {
        clear();
    }
    CompositeShape::CompositeShape(const CompositeShape& other) {
        std::size_t len = 0;
        if (other.length == 0) {
            length = 0;
            arr = nullptr;
            return;
        }
        length = other.length;
        arr = new Shape *[length];
        try {
            for (std::size_t i=0; i<length; i++) {

                arr[i] = other.arr[i]->clone();
                len++;
            }
        }
        catch (...) {
            for (std::size_t i=0; i<len; i++) {
                delete arr[i];
            }
            delete [] arr;
            throw;
        }
    }
    CompositeShape::CompositeShape(CompositeShape&& other) noexcept {
        arr = other.arr;
        other.arr = nullptr;
        length = other.length;
        other.length = 0;
    }
    CompositeShape& CompositeShape::operator=(const CompositeShape& other) {
        if (this == &other) {
            return *this;
        }
        CompositeShape temp(other);
        clear();
        arr = temp.arr;
        length = temp.length;
        temp.arr = nullptr;
        temp.length = 0;
        return *this;
    }
    CompositeShape& CompositeShape::operator=(CompositeShape&& other) {
        if (this == &other) {
            return *this;
        }
        clear();
        arr = other.arr;
        length = other.length;
        other.arr = nullptr;
        other.length = 0;
        return *this;
    }
}
