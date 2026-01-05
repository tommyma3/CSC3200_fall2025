#include "student_string.h"

using string = student_std::string;

string::string() : strlen(0) {
    c_str[0] = '\0';
}

string::string(const char* str) {
    
    strlen = 0;
    while (str[strlen] != '\0' && strlen < MAXLEN - 1) {
        c_str[strlen] = str[strlen];
        strlen++;
    }
    c_str[strlen] = '\0';
}

string::string(const string& other) : strlen(other.strlen) {
    
    for (int i = 0; i < strlen; ++i) {
        c_str[i] = other.c_str[i];
    }
    c_str[strlen] = '\0';
}

string::~string() {

}

int string::get_strlen() const {
    return strlen;
}

const char* string::get_c_str() const {
    return c_str;
}

void string::strcat(const string& other) {
    
    for (int i = 0; i < other.strlen && strlen < MAXLEN - 1; ++i) {
        c_str[strlen] = other.c_str[i];
        strlen++;
    }
    c_str[strlen] = '\0';
}

string& string::operator=(const string& other) {
    
    if (this == &other) {
        return *this;
    }

    strlen = other.strlen;
    for (int i = 0; i < strlen; ++i) {
        c_str[i] = other.c_str[i];
    }
    c_str[strlen] = '\0';
    return *this;
}

string& string::operator+=(const string& other) {
    
    strcat(other);
    return *this;
}

char& string::operator[](int index) {
    return c_str[index];
}

const char& string::operator[](int index) const {
    return c_str[index];
}

void string::to_upper() {
    
    for (int i = 0; i < strlen; ++i) {
        if (c_str[i] >= 'a' && c_str[i] <= 'z') {
            c_str[i] += ('A' - 'a');
        }
    }
}

void string::to_lower() {
    
    for (int i = 0; i < strlen; ++i) {
        if (c_str[i] >= 'A' && c_str[i] <= 'Z') {
            c_str[i] -= ('A' - 'a');
        }
    }
}

void string::strcopy(const string& other) {
    
    strlen = other.strlen;
    for (int i = 0; i < strlen; ++i) {
        c_str[i] = other.c_str[i];
    }
    c_str[strlen] = '\0';
}

bool string::equals(const string& other) const {
    
    if (strlen != other.strlen) {
        return false;
    }
    for (int i = 0; i < strlen; ++i) {
        if (c_str[i] != other.c_str[i]) {
            return false;
        }
    }
    return true;
}

bool string::equals_ignore_case(const string& other) const {
    
    if (strlen != other.strlen) {
        return false;
    }
    for (int i = 0; i < strlen; ++i) {
        char c_current = c_str[i];
        char c_other = other.c_str[i];
        if (c_current >= 'a' && c_current <= 'z') {
            if (c_current + ('A' - 'a') == c_other) {
                continue;
            }
        }
        if (c_current >= 'A' && c_current <= 'Z') {
            if (c_current - ('A' - 'a') == c_other) {
                continue;
            }
        }
        if (c_current != c_other) {
            return false;
        }
    }
    return true;
}

void string::trim() {
    
    int start = 0;
    while (start < strlen && c_str[start] == ' ') {
        start++;
    }
    if (start == strlen) {
        // The string is all spaces
        strlen = 0;
        c_str[0] = '\0';
        return;
    }

    int end = strlen - 1;
    while (end >= 0 && c_str[end] == ' ') {
        end--;
    }

    int new_len = end - start + 1;

    for (int i = 0; i < new_len; ++i) {
        c_str[i] = c_str[start + i];
    }

    strlen = new_len;
    c_str[strlen] = '\0';

}

bool string::is_alphabetic() const {
    
    for (int i = 0; i < strlen; ++i) {
        char c = c_str[i];
        if (!((c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z'))) {
            return false;
        }
    }
    return true;
}

