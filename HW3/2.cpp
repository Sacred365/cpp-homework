#include <iostream>
#include <string>
#include <vector>
#include <concepts>

/*
концепт проверяет == и <<. vector<int> не подходит.
свой метод - HasFirst. сравнивает первый элемент с заданным
*/


template <typename T>
concept PairType = requires(const T& a, const T& b,
                            std::ostream& out) {
    { a == b } -> std::convertible_to<bool>;
    { out << a } -> std::same_as<std::ostream&>;
};

template <PairType T, PairType U>
class Pair {
public:
    T first;
    U second;

    Pair(const T& a, const U& b)
        : first{a}, second{b} {}

    bool operator==(const Pair& other) const {
        return first == other.first &&
               second == other.second;
    }

    friend std::ostream& operator<<(std::ostream& out,
                                    const Pair& pair) {
        out << '(' << pair.first << ", " << pair.second << ')';
        return out;
    }

    Pair<U, T> SwapParts() const {
        return Pair<U, T>(second, first);
    }
};

template <typename T>
void Print(const std::vector<T>& records) {
    for (size_t i = 0; i < records.size(); ++i) {
        if (i != 0) {
            std::cout << ' ';
        }
        std::cout << records[i];
    }
    std::cout << '\n';
}

template <typename T>
void Equal(const std::vector<T>& records, int i, int j) {
    int size = static_cast<int>(records.size());

    if (i < 0 || j < 0 || i >= size || j >= size) {
        std::cout << "error\n";
        return;
    }

    if (records[i] == records[j]) {
        std::cout << "equal\n";
    } else {
        std::cout << "not equal\n";
    }
}

int main() {
    std::vector<Pair<std::string, int>> rooms;
    std::vector<Pair<int, std::string>> courses;

    std::string command;

    while (std::cin >> command) {
        if (command == "quit") {
            break;
        }

        if (command == "put") {
            std::string type;
            std::cin >> type;

            if (type == "room") {
                std::string name;
                int aud;

                std::cin >> name >> aud;
                rooms.push_back({name, aud});
            } else if (type == "course") {
                int slot;
                std::string title;

                std::cin >> slot >> title;
                courses.push_back({slot, title});
            } else {
                std::cout << "error\n";
            }
        } else if (command == "print") {
            std::string type;
            std::cin >> type;

            if (type == "room") {
                Print(rooms);
            } else if (type == "course") {
                Print(courses);
            } else {
                std::cout << "error\n";
            }
        } else if (command == "find") {
            std::string type;
            std::string name;
            std::cin >> type >> name;

            if (type != "room") {
                std::cout << "error\n";
                continue;
            }

            bool found = false;

            for (const auto& pair : rooms) {
                if (pair.first == name) {
                    std::cout << pair << '\n';
                    found = true;
                    break;
                }
            }

            if (!found) {
                std::cout << "error\n";
            }
        } else if (command == "eq") {
            std::string type;
            int i;
            int j;

            std::cin >> type >> i >> j;

            if (type == "room") {
                Equal(rooms, i, j);
            } else if (type == "course") {
                Equal(courses, i, j);
            } else {
                std::cout << "error\n";
            }
        } else {
            std::cout << "error\n";
        }
    }
}