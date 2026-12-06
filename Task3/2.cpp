/*
1. Концепты:
- Streamable: тип можно вывести в поток (os << value).
- EqualityComparable: у типа есть operator== (a == b).
- Addable: у типа есть operator+ (a + b), результат приводится к T.

2. Пример типа, для которого Pair не скомпилируется:
Pair<vector, int> p;
У вектора нет ни +, ни <<, ни ==.   

3. Своё дополнение:
- шаблонная функция smart_add: для std::string склеивает через слэш (стр1/стр2),
  для остальных типов обычное сложение;
- operator+ у Pair (покомпонентное сложение через smart_add), доступен только если
  оба типа Addable. В main доступен командами "add room i j" и "add course i j".
*/

#include <concepts>
#include <iostream>
#include <limits>
#include <string>
#include <type_traits>
#include <vector>

template <typename T>
concept Streamable = requires(std::ostream& os, const T& value) {
    { os << value } -> std::same_as<std::ostream&>;
};

template <typename T>
concept EqualityComparable = requires(const T& a, const T& b) {
    { a == b } -> std::convertible_to<bool>;
};

template <typename T>
concept Addable = requires(const T& a, const T& b) {
    { a + b } -> std::convertible_to<T>;
};

template <typename T>
T smart_add(const T& a, const T& b) {
    if constexpr (std::is_same_v<T, std::string>) {
        return a + "/" + b;
    } else {
        return a + b;
    }
}

template <Streamable T, Streamable L>
    requires EqualityComparable<T> && EqualityComparable<L>
class Pair {
public:
    T first;
    L second;

    Pair(const T& f, const L& s) : first(f), second(s) {}

    bool operator==(const Pair& p) const {
        return first == p.first && second == p.second;
    }

    Pair operator+(const Pair& other) const
        requires Addable<T> && Addable<L>
    {
        return Pair(smart_add(first, other.first), smart_add(second, other.second));
    }

    friend std::ostream& operator<<(std::ostream& os, const Pair& p) {
        os << "(" << p.first << ", " << p.second << ")";
        return os;
    }
};

bool isValidIndex(int i, size_t size) {
    return i >= 0 && i < static_cast<int>(size);
}

void skipLine() {
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
}

template <typename P>
void printAll(const std::vector<P>& journal) {
    for (size_t i = 0; i < journal.size(); ++i) {
        if (i) std::cout << ' ';
        std::cout << journal[i];
    }
    std::cout << "\n";
}

template <typename P>
void compareAt(const std::vector<P>& journal) {
    int i, j;
    std::cin >> i >> j;
    if (isValidIndex(i, journal.size()) && isValidIndex(j, journal.size())) {
        std::cout << (journal[i] == journal[j] ? "equal" : "not equal") << "\n";
    } else {
        std::cout << "error\n";
    }
}

template <typename P>
void addAt(const std::vector<P>& journal) {
    int i, j;
    std::cin >> i >> j;
    if (isValidIndex(i, journal.size()) && isValidIndex(j, journal.size())) {
        std::cout << (journal[i] + journal[j]) << "\n";
    } else {
        std::cout << "error\n";
    }
}

void handleRoomCommands(const std::string& cmd, std::vector<Pair<std::string, int>>& journal) {
    if (cmd == "put") {
        std::string name;
        int aud;
        std::cin >> name >> aud;
        journal.emplace_back(name, aud);
    } else if (cmd == "print") {
        printAll(journal);
    } else if (cmd == "find") {
        std::string name;
        std::cin >> name;
        for (const auto& p : journal) {
            if (p.first == name) {
                std::cout << p << "\n";
                return;
            }
        }
        std::cout << "error\n";
    } else if (cmd == "eq") {
        compareAt(journal);
    } else if (cmd == "add") {
        addAt(journal);
    } else {
        std::cout << "error\n";
        skipLine();
    }
}

void handleCourseCommands(const std::string& cmd, std::vector<Pair<int, std::string>>& journal) {
    if (cmd == "put") {
        int slot;
        std::string title;
        std::cin >> slot >> title;
        journal.emplace_back(slot, title);
    } else if (cmd == "print") {
        printAll(journal);
    } else if (cmd == "eq") {
        compareAt(journal);
    } else if (cmd == "add") {
        addAt(journal);
    } else {
        std::cout << "error\n";
        skipLine();
    }
}

int main() {
    std::vector<Pair<std::string, int>> roomJournal;
    std::vector<Pair<int, std::string>> courseJournal;
    std::string cmd;

    while (std::cin >> cmd && cmd != "quit") {
        std::string type;
        std::cin >> type;

        if (type == "room") {
            handleRoomCommands(cmd, roomJournal);
        } else if (type == "course") {
            handleCourseCommands(cmd, courseJournal);
        } else {
            std::cout << "error\n";
            skipLine();
        }
    }
    return 0;
}
