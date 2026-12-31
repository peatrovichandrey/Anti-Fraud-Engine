// g++ -std=c++20 -Wall -Wextra -pedantic kr2.cpp -o kr2
#include <algorithm>
#include <cassert>
#include <iostream>
#include <memory>
#include <sstream>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>

// 29–36. Один ресурс и пять специальных функций.
// В прикладном коде вместо ручного управления здесь удобнее std::vector<int>.
class Buffer {
    std::size_t n_;
    int* data_;
public:
    explicit Buffer(std::size_t n = 0) : n_(n), data_(n ? new int[n]{} : nullptr) {}
    ~Buffer() { delete[] data_; }
    Buffer(const Buffer& b) : Buffer(b.n_) {
        if (n_) std::copy_n(b.data_, n_, data_);
    }
    Buffer& operator=(const Buffer& b) {
        Buffer tmp(b);
        swap(tmp);
        return *this;
    }
    Buffer(Buffer&& b) noexcept
        : n_(std::exchange(b.n_, 0)), data_(std::exchange(b.data_, nullptr)) {}
    Buffer& operator=(Buffer&& b) noexcept {
        Buffer tmp(std::move(b));
        swap(tmp);
        return *this;
    }
    void swap(Buffer& b) noexcept {
        std::swap(n_, b.n_);
        std::swap(data_, b.data_);
    }
    std::size_t size() const { return n_; }
    int& operator[](std::size_t i) { return data_[i]; }
    const int& operator[](std::size_t i) const { return data_[i]; }
};

// 37–41. Два пути к одному виртуальному базовому подобъекту.
struct Device {
    int id = 0;
    virtual std::string name() const = 0;
    virtual ~Device() = default;
};
struct Printer : virtual Device {};
struct Scanner : virtual Device {};
struct Combo final : Printer, Scanner {
    std::string name() const override { return "МФУ"; }
};

// 42–44. Шаблон стека с проверкой на пустоту.
template<class T>
class Stack {
    std::vector<T> items;
public:
    void push(T x) { items.push_back(std::move(x)); }
    void pop() {
        if (items.empty()) throw std::out_of_range("Пустой стек");
        items.pop_back();
    }
    const T& top() const {
        if (items.empty()) throw std::out_of_range("Пустой стек");
        return items.back();
    }
};

int main() {
    Buffer a(2);
    a[0] = 7;
    Buffer b = a;
    b[0] = 9;
    assert(a[0] == 7);
    Buffer c = std::move(b);
    assert(b.size() == 0 && c[0] == 9);
    b = a;
    a = std::move(c);
    assert(a[0] == 9 && b[0] == 7 && c.size() == 0);
    std::cout << a[0] << ' ' << b[0] << '\n';

    std::unique_ptr<Device> d = std::make_unique<Combo>();
    auto* p = dynamic_cast<Printer*>(d.get());
    auto* s = dynamic_cast<Scanner*>(d.get());
    assert(p && s);
    p->id = 42;
    assert(s->id == 42);
    std::cout << d->name() << ' ' << s->id << '\n';

    Stack<int> st;
    st.push(4);
    st.push(8);
    assert(st.top() == 8);
    st.pop();
    assert(st.top() == 4);
    std::cout << st.top() << '\n';

    // 45–50. Чтение, обработка и вывод разделены на этапы.
    std::istringstream input("5 2 7 2 9");
    std::vector<int> values;
    for (int x; input >> x;) values.push_back(x);
    std::sort(values.begin(), values.end());
    int limit = 5;
    auto first = std::find_if(values.begin(), values.end(),
                              [limit](int x) { return x >= limit; });
    std::ostringstream result;
    for (auto it = first; it != values.end(); ++it) result << *it << ' ';
    assert(result.str() == "5 7 9 ");
    std::cout << result.str() << '\n';
}
