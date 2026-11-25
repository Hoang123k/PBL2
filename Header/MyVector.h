#pragma once
#include <stdexcept>
#include <utility> // std::move

template <typename T>
class MyVector
{
private:
    T *data;
    int size;
    int capacity;

    void resize(int newCapacity)
    {
        T *newData = new T[newCapacity];
        for (int i = 0; i < size; ++i)
        {
            newData[i] = std::move(data[i]); // Bắt buộc dùng std::move cho unique_ptr
        }
        delete[] data;
        data = newData;
        capacity = newCapacity;
    }

public:
    // Constructor & Destructor
    MyVector() : data(nullptr), size(0), capacity(0) {}

    ~MyVector()
    {
        delete[] data;
    }

    // Copy Constructor & Copy Assignment (dùng cho Phieunhap, Chitietphieunhap)
    MyVector(const MyVector &other) : size(other.size), capacity(other.capacity)
    {
        data = (capacity > 0) ? new T[capacity] : nullptr;
        for (int i = 0; i < size; ++i)
        {
            data[i] = other.data[i];
        }
    }

    MyVector &operator=(const MyVector &other)
    {
        if (this != &other)
        {
            delete[] data;
            size = other.size;
            capacity = other.capacity;
            data = (capacity > 0) ? new T[capacity] : nullptr;
            for (int i = 0; i < size; ++i)
            {
                data[i] = other.data[i];
            }
        }
        return *this;
    }

    // Move Constructor & Move Assignment
    MyVector(MyVector &&other) noexcept
        : data(other.data), size(other.size), capacity(other.capacity)
    {
        other.data = nullptr;
        other.size = 0;
        other.capacity = 0;
    }

    MyVector &operator=(MyVector &&other) noexcept
    {
        if (this != &other)
        {
            delete[] data;
            data = other.data;
            size = other.size;
            capacity = other.capacity;
            other.data = nullptr;
            other.size = 0;
            other.capacity = 0;
        }
        return *this;
    }

    // Thêm phần tử (hỗ trợ cả sao chép lẫn std::move)
    void push_back(const T &value)
    {
        if (size == capacity)
        {
            resize(capacity == 0 ? 4 : capacity * 2);
        }
        data[size++] = value;
    }

    void push_back(T &&value)
    {
        if (size == capacity)
        {
            resize(capacity == 0 ? 4 : capacity * 2);
        }
        data[size++] = std::move(value);
    }

    // Xóa phần tử tại vị trí con trỏ/iterator (tương thích với begin() + index và vòng lặp it)
    T *erase(T *pos)
    {
        if (pos < data || pos >= data + size)
            return end();
        int index = static_cast<int>(pos - data);
        for (int i = index; i < size - 1; ++i)
        {
            data[i] = std::move(data[i + 1]);
        }
        --size;
        return data + index;
    }

    void clear()
    {
        delete[] data;
        data = nullptr;
        size = 0;
        capacity = 0;
    }

    int Size() const { return size; }
    bool empty() const { return size == 0; }

    // Truy cập chỉ số
    T &operator[](int index)
    {
        if (index < 0 || index >= size)
            throw std::out_of_range("Index out of range");
        return data[index];
    }

    const T &operator[](int index) const
    {
        if (index < 0 || index >= size)
            throw std::out_of_range("Index out of range");
        return data[index];
    }

    // Con trỏ đầu/cuối đóng vai trò Iterator (hỗ trợ range-based for và erase)
    T *begin() { return data; }
    T *end() { return data + size; }
    const T *begin() const { return data; }
    const T *end() const { return data + size; }
};