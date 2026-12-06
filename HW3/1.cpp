#include <iostream>
#include <exception>
#include <vector>
#include <utility>
#include<sstream>
#include <string>
/*
своя комманда - avg. счиатает среднею оценку. кидает ошибку если журнал пустой
*/

class LabError: public std::exception {

};
class RangeError: public LabError {
public:
    const char* what() const noexcept override {
        return "score out of range";
    }
};
class StateError : public LabError {
private:
        const char* message_;

public:
    explicit StateError(const char* message): message_{message} {}

    const char* what() const noexcept override {
        return message_;
  }
};
class ParseError: public LabError {
public:
    const char* what() const noexcept override {
        return "unknown command";
    }
};
class ArgumentsError : public ParseError {
 public:
  const char* what() const noexcept override {
    return "not enough arguments";
  }
};

class Journal {
private:
    std::vector<std::pair<int,int>> records_;
public:
    void Add(int id, int score) {
        if (score < 0 || score > 10) {
            throw RangeError();
        }
        records_.push_back({id, score});
    }

    void Undo() {
        if(records_.empty()) {
            throw StateError("nothing to undo");
        }
        records_.pop_back();

    }
    void List() const {
        if (records_.empty()) {
            std::cout << "(empty)" << "\n";
            return;
        }
        for (const std::pair<int,int>& a: records_) {
            std::cout << a.first << ":" << a.second << " ";
        }
        std::cout << "\n";
    }
    void Avg() const {
        if (records_.empty()) {
            throw StateError("journal is empty");
        }
        double sum {0};
        for(const auto& a: records_) {
            sum+= a.second;
        }
        std::cout << sum/records_.size() << "\n";
    }
};

int main() {
    Journal journal;
    std::string line;
    while(std::getline(std::cin, line)) {
        try {
            std::string command;
            std::istringstream stream(line);
            stream >> command;
            if (command == "stop") {
                    break;
            }
            if (command == "add") {
                int id;
                int score;

                if (!(stream >> id >> score)) {
                    throw ArgumentsError();
                }

                journal.Add(id, score);

            } else if (command == "undo") {
                journal.Undo();
            } else if (command == "list") {
                journal.List();
            } else if (command == "avg") {
                journal.Avg();
            } else {
                throw ParseError();
            }

        } catch(const LabError& error) {
            std::cout << "error: " << error.what() << "\n";
        }
    }
}