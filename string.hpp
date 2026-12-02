#pragma once

#include <iostream>

class String {
private:
    char* data_;
    size_t size_;
    size_t capacity_;
    void Reallocate(size_t new_capacity); // фича + делаем приватной, так как не хотим открыть доступ другим к ней

public:

    String(const char*);
    String(size_t n, char c);
    String();
    String(const String& rhs);
    ~String();
    
    String& operator=(const String& rhs);



    char& operator[](size_t index);
    const char& operator[](size_t index) const;

    size_t Length() const;
    size_t Size() const;
    size_t Capacity() const;

    void PushBack(char c);
    void PopBack();

    char& Front();
    const char& Front() const;

    char& Back();
    const char& Back() const;


    String& operator+=(const String& rhs);
    String& operator+=(char c);
    

    size_t Find(const String& substr, size_t start = 0) const;
    size_t Rfind(const String& substring) const;

    String Substr(size_t start, size_t count) const;

    bool Empty() const;

    void Clear();

    void ShrinkToFit();


    char* Data();
    const char* Data() const;
};

String operator+(const String& lhs, const String& rhs);
String operator+(const String& lhs, char rhs);
String operator+(char lhs, const String& rhs);


std::ostream& operator<<(std::ostream& out, const String& rhs);
std::istream& operator>>(std::istream& input, String& rhs);

bool operator==(const String& lhs, const String& rhs);
bool operator!=(const String& lhs, const String& rhs);
bool operator<(const String& lhs, const String& rhs);
bool operator>(const String& lhs, const String& rhs);
bool operator<=(const String& lhs, const String& rhs);
bool operator>=(const String& lhs, const String& rhs);