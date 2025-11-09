#ifndef QVMLBR_TENSOR_H
#define QVMLBR_TENSOR_H

#include <initializer_list>
#include <cstring>
#include <memory>
#include "Vector.h"
#include "Exceptions.h"
#include <sstream>
#include <utility>

template <typename T> class Tensor {
private:
    Vector<std::size_t> size;
    std::size_t element_count;
    std::unique_ptr<T[]> buffer;
protected:
    T* getbuffer(){
        return buffer.get();
    }
public:
    explicit Tensor() { //0 arg constructor
        buffer = nullptr;
        size = {0};
        element_count = 0;
    }

    Tensor(Vector<T>& l, Vector<std::size_t>& dimensions) {
        buffer.reset(l.rob(element_count)); //steals the data from the vector!
        size = dimensions;
    }

    Tensor(const Vector<T>& l, const Vector<std::size_t>& dimensions) {
        element_count = l.size();
        buffer = std::make_unique<T[]>(element_count);
        int i = 0;
        for (auto it = l.begin(); it != l.end(); ++it){
            buffer[i++] = *it;
        }
        size = dimensions;
    }

    Tensor(Vector<T>&& l, Vector<std::size_t>&& dimensions) noexcept {
        buffer.reset(l.rob(element_count)); //steals the data from the vector!
        size = std::move(dimensions);
    }

    ~Tensor() = default;

    Tensor(const Tensor<T>& other) { //copy constructor
        buffer.reset(new T[other.element_count]); //unique pointer should always resize
        element_count = other.element_count;
        size = other.size;
        std::copy(other.buffer.get(), other.buffer.get() + element_count, buffer.get()); //copy instead of memcpy
    }

    Tensor(Tensor<T>&& other) noexcept : Tensor<T>() {
        swap(*this, other);
    } //move constructor

    Tensor<T>& operator=(const Tensor<T>& other) { //copy assignment based on copy and swap
        Tensor<T> temp(other);
        swap(*this, temp);
        return *this;
    }

    Tensor<T>& operator=(Tensor<T>&& other) noexcept { // move assignment
        if(this != &other){
            size = other.size;
            element_count = other.element_count;
            buffer = std::move(other.buffer);
        }
        return *this;
    }

    friend void swap(Tensor<T>& one, Tensor<T>& other){ //why public friend member function: https://stackoverflow.com/questions/5695548/public-friend-swap-member-function
        using std::swap;
        swap(one.size, other.size);
        swap(one.element_count, other.element_count);
        swap(one.buffer, other.buffer);
    }

    /*T& operator[](std::size_t index) noexcept {
        return buffer[index];
    }

     operator[](Vector<std::size_t indexvector>) noexcept {
        return buffer[index];
    }

    const T& operator[](std::size_t index) const noexcept {
        return buffer[index];
    }*/
    /*const T& at(std::size_t index) const {
        if (size <= index)
            throw std::out_of_range("Vector index too large!");
        return buffer[index];
    }*/

    Tensor<T> operator+(const Tensor<T>& other){
        if (other.size != size)
            throw TensorException::IncompatibleTensorSize("Tensor sum only possible if Tensor dimensions are equal!");
        Tensor result{*this};
        auto it = result.buffer.get();
        auto en = it + element_count;
        auto ot = other.buffer.get();
        for ( ; it != en; it++, ot++) {
            *it += *ot;
        }
        return std::move(result);
    }

    std::size_t ElementCount() {
        return element_count;
    }

    Vector<std::size_t> dimensions() {
        return size;
    }
};

template<typename T>
std::ostream& operator<<(std::ostream &ostream, Tensor<T> tensor){

    for (std::size_t i = 0; i < tensor.ElementCount(); ++i) {
        
    }
}



#endif //QVMLBR_TENSOR_H