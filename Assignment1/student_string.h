#pragma once

#define MAXLEN 256

namespace student_std {

class string {
public:
    string();
    string(const char* str);
    string(const string& other);
    ~string();

    int get_strlen() const;
    const char* get_c_str() const;
    void strcat(const string&);
    string& operator=(const string&);
    string& operator+=(const string&);
    char& operator[](int);
    const char& operator[](int) const;

    void to_upper();
    void to_lower();
    void strcopy(const string&);
    bool equals(const string&) const;
    bool equals_ignore_case(const string&) const;
    void trim(); // Removes spaces ' ' from beginning and end
    bool is_alphabetic() const;

private:
    char c_str[MAXLEN];
    int strlen;
};

}