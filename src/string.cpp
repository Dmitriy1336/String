#include "../string.hpp"
#include <cstring>
#include <algorithm>


String::String(const char* str) {
    size_ = std::strlen(str);
    capacity_ = size_;
    data_ = new char[capacity_+1];
    std::memcpy(data_, str, size_+1);
}

String::String(size_t n, char c) {
    size_ = n;
    capacity_ = size_*2;
    data_= new char[capacity_+1];
    std::fill(data_, data_+n, c);
    data_[n] = '\0';
}

String::String() {
    size_ = 0;
    capacity_ = 0;
    data_ = new char[capacity_+1];
    *data_ = '\0';
}

String::String(const String& rhs) {
    size_ = rhs.size_;
    capacity_ = rhs.capacity_;
    data_ = new char[capacity_+1];
    std::memcpy(data_, rhs.Data(), size_+1);
}

String::~String() {
    delete[] data_;
}

String& String::operator=(const String& rhs) {
    if (this == &rhs) {
        return *this;
    }
    if (capacity_ < rhs.size_) {
        char* new_data = new char[rhs.capacity_ + 1];
        delete[] data_;
        data_ = new_data;
        capacity_ = rhs.capacity_;
    }

    size_ = rhs.size_;
    std::memcpy(data_, rhs.data_, size_ + 1);

    return *this;
}

void String::Reallocate(size_t new_capacity) { // заиспользуем его потом
    char* new_data_ = new char[new_capacity+1];
    std::memcpy(new_data_, data_, size_+1);
    delete[] data_;
    data_ = new_data_;
    capacity_ = new_capacity;
}

void String::PushBack(char c) {
    if (size_ + 1 > capacity_) {
        Reallocate(capacity_ == 0 ? 1 : capacity_ * 2);
    }
    data_[size_] = c;
    ++size_;
    data_[size_] = '\0';
}

void String::PopBack() {
    if (size_ == 0) {
        return;
    }
    --size_;
    data_[size_] = '\0';
}

void String::Clear() {
    size_ = 0;
    data_[0] = '\0';
}

void String::ShrinkToFit() {
    if (capacity_ != size_) {
        Reallocate(size_);
    }
}

size_t String::Size() const {
    return size_;
}
size_t String::Length() const {
    return size_;
}
size_t String::Capacity() const {
    return capacity_;
}
bool String::Empty() const {
    return size_ == 0;
}

char& String::operator[](size_t index) {
    return data_[index];
}
const char& String::operator[](size_t index) const {
    return data_[index];
}

char* String::Data() {
    return data_;
}
const char* String::Data() const {
    return data_;
}

char& String::Front() {
    return data_[0];
}

const char& String::Front() const {
    return data_[0];

}

char& String::Back() {
    return data_[size_-1];
}

const char& String::Back() const {
    return data_[size_-1];
}

String& String::operator+=(char c) {
    PushBack(c);
    return *this;

}

String& String::operator+=(const String& rhs) {
    if (size_ + rhs.size_ > capacity_) {
        Reallocate(std::max(capacity_ * 2, size_ + rhs.size_));    }
    std::memmove(data_ + size_, rhs.data_, rhs.size_ + 1); // используем не memcpy, так как здесь пересекаются области для чтения и копирования
    size_ += rhs.size_;
    return *this;
}

String operator+(const String& lhs, const String& rhs) {
    String res;
    res += lhs;
    res += rhs;
    return res;
}

String operator+(const String& lhs, char c) {
    String res;
    res += lhs;
    res += c;
    return res;
}

String operator+(char c, const String& rhs) {
    String res;
    res += c;
    res += rhs;
    return res;
}

bool operator==(const String& lhs, const String& rhs) {
    return lhs.Size() == rhs.Size() &&
           std::memcmp(lhs.Data(), rhs.Data(), lhs.Size()) == 0;
}

bool operator<(const String& lhs, const String& rhs) {
    size_t n = std::min(lhs.Size(), rhs.Size());
    int res = std::memcmp(lhs.Data(), rhs.Data(), n);

    if (res == 0) {
        return lhs.Size() < rhs.Size();
    }

    return res < 0;
}

bool operator>(const String& lhs, const String& rhs) {
    return rhs < lhs;
}

bool operator<=(const String& lhs, const String& rhs) {
    return !(rhs < lhs);
}

bool operator>=(const String& lhs, const String& rhs) {
    return !(lhs < rhs);
}

bool operator!=(const String& lhs, const String& rhs) {
    return !(lhs == rhs);
}
size_t String::Find(const String& substr, size_t start) const {
    if (start > Size() || substr.Size() > Size() - start) {
        return Size();
    }

    for (size_t i = start; i <= Size() - substr.Size(); ++i) {
        if (std::memcmp(Data() + i, substr.Data(), substr.Size()) == 0) {
            return i;
        }
    }

    return Size();
}

size_t String::Rfind(const String& substr) const {
    size_t result = Size();
    size_t pos = Find(substr);

    while (pos != Size()) {
        result = pos;
        pos = Find(substr, pos + 1);
    }

    return substr.Empty() ? Size() : result;
}

String String::Substr(size_t start, size_t count) const {
    if (start > Size()) {
        return String();
    }
    if (count > Size() - start) {
        count = Size() - start;
    }
    String res(count, '\0');
    std::memcpy(res.Data(), data_ + start, count);
    return res;
}

std::ostream& operator<<(std::ostream& out, const String& str) {
    out.write(str.Data(), str.Size());
    return out;
}

std::istream& operator>>(std::istream& in, String& str) {
    str.Clear();
    in >> std::ws;

    char c;
    while (in.get(c)) {
        if (c == ' ' || c == '\n' || c == '\t' ||
            c == '\r' || c == '\v' || c == '\f') {
            in.unget();
            break;
        }

        str.PushBack(c);
    }

    if (!str.Empty() && in.eof()) {
        in.clear(in.rdstate() & ~std::ios::failbit);
    }

    return in;
}