#ifndef STRING_HPP
#define STRING_HPP
#include <cstring>
#include <string>

template<int N>
class String {
public:
    char s[N];
    int len;
    String() : len(0) { memset(s, 0, sizeof(s)); }
    String(const std::string &str) {
        len = str.size();
        memcpy(s, str.c_str(), len);
        s[len] = '\0';
    }
    friend bool operator < (const String &x, const String &y) {
        return strcmp(x.s, y.s) < 0;
    }
    friend bool operator == (const String &x, const String &y) {
        return !strcmp(x.s, y.s);
    }
    friend bool operator != (const String &x, const String &y) {
        return strcmp(x.s, y.s);
    }
    friend std::ostream &operator << (std::ostream &out, const String &str) {
        out << str.s;
        return out;
    }
};
#endif //STRING_HPP