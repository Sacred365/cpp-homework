#include <iostream>
#include <stdexcept>
#include <string>

/*
ресурс - принтер. свой метод - Rename. меняет имя.
released до catch и free после показывают освобождение ресурса
*/

class LabLock {
private:
    std::string name_;
    inline static bool acquired_ = false;

public:
    explicit LabLock(const std::string& name) : name_{name} {
        if (acquired_) {
            throw std::runtime_error("resource is busy");
        }

        acquired_ = true;
        std::cout << "acquired " << name_ << '\n';
    }

    ~LabLock() {
        acquired_ = false;
        std::cout << "released " << name_ << '\n';
    }

    LabLock(const LabLock&) = delete;
    LabLock& operator=(const LabLock&) = delete;

    void Use() const {
        if (!acquired_) {
            throw std::runtime_error("resource is not acquired");
        }

        std::cout << "using " << name_ << '\n';
    }

    static bool IsAcquired() {
        return acquired_;
    }

    void Rename(const std::string& name) {
        name_ = name;
    }
};

int main() {
    // Нормальный сценарий.
    {
        LabLock lock("lab-printer");
        lock.Use();
    }

    if (!LabLock::IsAcquired()) {
        std::cout << "free\n";
    }

    // Аварийный сценарий.
    try {
        LabLock lock("lab-printer");
        throw std::runtime_error("simulated failure");
    } catch (const std::exception& error) {
        std::cout << "error: " << error.what() << '\n';
    }

    if (!LabLock::IsAcquired()) {
        std::cout << "free\n";
    }
}