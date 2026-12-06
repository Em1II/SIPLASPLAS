#include <algorithm>
#include <cstring>
#include <iostream>
#include <map>
#include <string>
#include <utility>

class Draft {
private:
    char* data_;
    size_t size_;
    size_t capacity_;

    void AppendImpl(const char* s, size_t len) {
        if (len == 0) { return; }

        if (size_ + len > capacity_) {
            size_t new_cap = std::max(size_ + len, capacity_ * 2);
            char* new_data = new char[new_cap + 1];
            if (data_ != nullptr) {
                std::copy(data_, data_ + size_, new_data);
            }
            std::copy(s, s + len, new_data + size_);
            delete[] data_;
            data_ = new_data;
            capacity_ = new_cap;
        } else {
            std::copy(s, s + len, data_ + size_);
        }
        size_ += len;
        data_[size_] = '\0';
    }

public:
    Draft() : data_(nullptr), size_(0), capacity_(0) {}

    ~Draft() {
        delete[] data_;
    }

    Draft(const Draft& other) : data_(nullptr), size_(other.size_), capacity_(other.size_) {
        if (other.data_ != nullptr) {
            data_ = new char[capacity_ + 1];
            std::copy(other.data_, other.data_ + size_, data_);
            data_[size_] = '\0';
        }
    }

    Draft(Draft&& other) : data_(other.data_), size_(other.size_), capacity_(other.capacity_) {
        other.data_ = nullptr;
        other.size_ = 0;
        other.capacity_ = 0;
    }

    Draft& operator=(const Draft& other) {
        Draft tmp(other);
        Swap(*this, tmp);
        return *this;
    }

    Draft& operator=(Draft&& other) noexcept {
        Draft tmp(std::move(other));
        Swap(*this, tmp);
        return *this;
    }

    friend void Swap(Draft& one, Draft& two) noexcept {
        std::swap(one.data_, two.data_);
        std::swap(one.size_, two.size_);
        std::swap(one.capacity_, two.capacity_);
    }

    void Append(const char* s) {
        if (s == nullptr) { return; }
        AppendImpl(s, std::strlen(s));
    }

    void Append(const std::string& s) {
        AppendImpl(s.data(), s.size());
    }

    void Clear() {
        delete[] data_;
        data_ = nullptr;
        size_ = 0;
        capacity_ = 0;
    }

    friend std::ostream& operator<<(std::ostream& os, const Draft& draft) {
        if (draft.size_ == 0 || draft.data_ == nullptr) {
            os << "(empty)";
        } else {
            os << draft.data_ << " " << draft.size_;
        }
        return os;
    }
};

int main() {
    std::map<std::string, Draft> drafts;
    std::string cmd;

    while (std::cin >> cmd && cmd != "quit") {
        if (cmd == "new") {
            std::string name;
            std::cin >> name;
            drafts[name] = Draft();
        } else if (cmd == "append") {
            std::string name, text;
            std::cin >> name >> text;
            auto it = drafts.find(name);
            if (it != drafts.end()) {
                it->second.Append(text);
            }
        } else if (cmd == "copy") {
            std::string dst, src;
            std::cin >> dst >> src;
            auto d = drafts.find(dst);
            auto s = drafts.find(src);
            if (d != drafts.end() && s != drafts.end()) {
                d->second = s->second;
            }
        } else if (cmd == "move") {
            std::string dst, src;
            std::cin >> dst >> src;
            auto d = drafts.find(dst);
            auto s = drafts.find(src);
            if (d != drafts.end() && s != drafts.end()) {
                d->second = std::move(s->second);
            }
        } else if (cmd == "show") {
            std::string name;
            std::cin >> name;
            auto it = drafts.find(name);
            if (it != drafts.end()) {
                std::cout << it->second << "\n";
            }
        }
    }
    return 0;
}
