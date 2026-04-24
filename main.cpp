#include <iostream>
#include <string>
#include <cstring>
#include <cstdio>
using namespace std;

class mystring {
private:
    char* ch = nullptr;
    int len = 0;

    static char* alloc_and_copy(const char* src, int n) {
        if (n <= 0) return nullptr;
        char* p = new char[n];
        if (src) memcpy(p, src, n);
        return p;
    }

public:
    mystring() = default;

    mystring(int _len, int c) {
        if (_len > 0) {
            len = _len;
            ch = new char[len];
            memset(ch, (unsigned char)c, len);
        }
    }

    mystring(const string &c) {
        len = static_cast<int>(c.length());
        if (len > 0) ch = alloc_and_copy(c.data(), len);
    }

    mystring(const mystring& other) {
        len = other.len;
        if (len > 0) ch = alloc_and_copy(other.ch, len);
    }

    mystring(mystring&& other) noexcept {
        ch = other.ch;
        len = other.len;
        other.ch = nullptr;
        other.len = 0;
    }

    mystring& operator=(const mystring& other) {
        if (this == &other) return *this;
        char* newch = nullptr;
        if (other.len > 0) newch = alloc_and_copy(other.ch, other.len);
        delete[] ch;
        ch = newch;
        len = other.len;
        return *this;
    }

    mystring& operator=(mystring&& other) noexcept {
        if (this == &other) return *this;
        delete[] ch;
        ch = other.ch;
        len = other.len;
        other.ch = nullptr;
        other.len = 0;
        return *this;
    }

    ~mystring() {
        delete[] ch;
        ch = nullptr;
        len = 0;
    }

    char operator[](int x) const {
        if (x < 0 || x >= len) return '\0';
        return ch[x];
    }

    bool operator<(const mystring& rhs) const {
        int n = len < rhs.len ? len : rhs.len;
        for (int i = 0; i < n; ++i) {
            if (ch[i] != rhs.ch[i]) return ch[i] < rhs.ch[i];
        }
        return len < rhs.len;
    }

    void ADD(const mystring& other) {
        if (other.len == 0) return;
        if (len == 0) { *this = other; return; }
        if (this == &other) {
            mystring tmp(other);
            ADD(tmp);
            return;
        }
        char* newch = new char[len + other.len];
        memcpy(newch, ch, len);
        memcpy(newch + len, other.ch, other.len);
        delete[] ch;
        ch = newch;
        len += other.len;
    }

    void out() const {
        for (int i = 0; i < len; ++i) cout << ch[i];
    }

    int get_len() const { return len; }
};

string str_in1, str_in2;
int n, id;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    if (!(cin >> id)) return 0;
    if (id == 1) {
        mystring str1(100, 'a');
        str1.out(); puts("");
        // cout << str1 << endl;
    } else if (id == 2) {
        cin >> str_in1;
        mystring str2 = str_in1;
        cin >> n;
        for (int i = 0, x; i < n; ++i) {
            cin >> x;
            cout << str2[x] << '\n';
        }
    } else if (id == 3) {
        cin >> str_in1 >> str_in2;
        mystring str2 = str_in1;
        mystring str3 = str_in2;
        cout << (int)(str2 < str3) << '\n';
    } else if (id == 4) {
        cin >> str_in1 >> str_in2;
        mystring str2 = str_in1;
        mystring str3 = str_in2;
        str2.ADD(str3);
        str2.out(); puts("");
        // cout << str2 << endl;
    } else {
        cin >> str_in1 >> str_in2;
        mystring str2 = str_in1;
        mystring str3 = str_in2;
        cin >> n;
        for (int i = 0, x; i < n; ++i) {
            cin >> x;
            cout << str3[x] << '\n';
        }
        cout << str2.get_len() << " " << str3.get_len() << '\n';
        cout << (int)(str2 < str3) << '\n';
        str2.ADD(str3);
        str2.out(); puts("");
        // cout << str2 << endl;
        cout << str2.get_len() << '\n';
    }
    return 0;
}
