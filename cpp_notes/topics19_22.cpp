#include <concepts>
#include <functional>
#include <iostream>
#include <vector>
#include <cstddef>

// 19. Выбор функции во время выполнения
int add(int a, int b) { return a + b; }
int sub(int a, int b) { return a - b; }
using Op = int (*)(int, int);
int apply(int a, int b, Op op) { return op(a, b); }

void callbacks() {
    Op ops[] = {add, sub};
    for (Op op : ops) std::cout << apply(8, 3, op) << ' ';
    int k = 4;
    std::function<int(int)> scale = [k](int x) { return k*x; };
    std::cout << scale(5) << '\n';
}

// 20. Ручное управление памятью для демонстрации
void memory(std::size_t rows, std::size_t cols) {
    int* p = new int{42};
    int value = *p;
    delete p;
    p = nullptr;
    std::cout << value << '\n';

    int** m = new int*[rows]{};
    try {
        for (std::size_t i = 0; i < rows; ++i)
            m[i] = new int[cols]{};
    } catch (...) {
        for (std::size_t i = 0; i < rows; ++i) delete[] m[i];
        delete[] m;
        throw;
    }
    for (std::size_t i = 0; i < rows; ++i)
        for (std::size_t j = 0; j < cols; ++j)
            m[i][j] = static_cast<int>(10*i + j);
    int last = rows && cols ? m[rows-1][cols-1] : 0;
    for (std::size_t i = 0; i < rows; ++i) delete[] m[i];
    delete[] m;
    std::cout << last << '\n';

    std::vector<std::vector<int>> grid(rows, std::vector<int>(cols));
    if (rows && cols) grid[0][0] = 7;
}

// 21. Перегрузки и шаблоны
void show(int) { std::cout << "int\n"; }
void show(double) { std::cout << "double\n"; }

template<class T>
T bigger(T a, T b) { return a < b ? b : a; }

template<class T, std::size_t N>
constexpr std::size_t length(const T (&)[N]) { return N; }

template<class... Ts>
auto sum(Ts... xs) { return (0 + ... + xs); }

// 22. Ограничения
template<class T>
concept Addable = requires(T a, T b) {
    { a + b } -> std::same_as<T>;
};

template<Addable T>
T twice(T x) { return x + x; }

void kind(auto) { std::cout << "other\n"; }
void kind(std::integral auto) { std::cout << "integral\n"; }
void kind(std::signed_integral auto) { std::cout << "signed integral\n"; }

int main() {
    callbacks();
    memory(2, 3);
    show('A');
    show(2.5f);
    int arr[] = {3, 5, 7};
    std::cout << bigger<double>(2, 3.5) << ' ' << length(arr)
              << ' ' << sum(1, 2, 3) << '\n';
    static_assert(Addable<int> && !Addable<short>);
    std::cout << twice(6) << '\n';
    kind(4);
    kind(4u);
    kind(4.0);
}
