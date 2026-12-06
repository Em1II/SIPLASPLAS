// Моделируемый ресурс: лабораторный принтер ("lab-printer"), занимаемый на время работы.
// Страж LabLock: конструктор захватывает ресурс (флаг acquired_ и счётчик busy_count_),
// деструктор освобождает его (единая функция Release()).
//
// Своё расширение: метод Rename(new_name) — переименование захваченного ресурса
// (например, принтер перешёл на другую задачу). RAII не нарушается: флаг и счётчик
// не меняются, освобождение по-прежнему происходит только в деструкторе, и в логе
// released печатается уже с новым именем. Демонстрация — сценарий 3 в main.
//
// Как видно, что при исключении RAII сработал: в сценарии 2 строка released
// печатается раньше строки error: из catch (освобождает деструктор при разгоне стека,
// перед throw ничего не вызывается), а после catch PrintState() выводит free —
// счётчик активных захватов равен нулю.

#include <iostream>
#include <stdexcept>
#include <string>
#include <utility>

class LabLock {
public:
    explicit LabLock(std::string name) : name_(std::move(name)), acquired_(true) {
        ++busy_count_;
        std::cout << "acquired " << name_ << "\n";
    }

    ~LabLock() { Release(); }

    LabLock(const LabLock&) = delete;
    LabLock& operator=(const LabLock&) = delete;
    LabLock& operator=(LabLock&&) = delete;

    LabLock(LabLock&& other) noexcept
        : name_(std::move(other.name_)), acquired_(other.acquired_) {
        other.acquired_ = false;
    }

    void use() const {
        if (acquired_) std::cout << "using " << name_ << "\n";
    }

    void Rename(const std::string& new_name) {
        if (!acquired_) return;
        std::cout << "renamed " << name_ << " -> " << new_name << "\n";
        name_ = new_name;
    }

    static void PrintState() {
        if (busy_count_ == 0)
            std::cout << "free\n";
        else
            std::cout << "busy:" << busy_count_ << "\n";
    }

private:
    void Release() noexcept {
        if (!acquired_) return;
        acquired_ = false;
        --busy_count_;
        std::cout << "released " << name_ << "\n";
    }

    std::string name_;
    bool acquired_;
    inline static int busy_count_ = 0;
};

int main() {
    // Сценарий 1: нормальный.
    {
        LabLock lock("lab-printer");
        lock.use();
    }
    LabLock::PrintState();

    // Сценарий 2: аварийный.
    try {
        LabLock lock("lab-printer");
        lock.use();
        throw std::runtime_error("simulated failure");
    } catch (const std::exception& e) {
        std::cout << "error: " << e.what() << "\n";
    }
    LabLock::PrintState();

    // Сценарий 3: расширение Rename.
    {
        LabLock lock("lab-printer");
        lock.Rename("lab-scanner");
        lock.use();
    }
    LabLock::PrintState();

    return 0;
}
