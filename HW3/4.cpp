#include <iostream>
#include <vector>
#include <string>
#include <functional>
#include <algorithm>

/*
своя комманда - filter_priority. оставляет заявки с приоритетом >= k через лямбду
*/

struct Request {
    int id;
    int course;
    int priority;
};

class IsCourse {
private:
    int course_;

public:
    explicit IsCourse(int course) : course_{course} {}

    bool operator()(const Request& request) const {
        return request.course == course_;
    }
};

void Filter(std::vector<Request>& requests,
            std::function<bool(const Request&)> predicate) {
    std::vector<Request> result;

    for (const auto& request : requests) {
        if (predicate(request)) {
            result.push_back(request);
        }
    }

    requests.swap(result);
}

void Print(const std::vector<Request>& requests) {
    if (requests.empty()) {
        std::cout << "(empty)\n";
        return;
    }

    for (size_t i = 0; i < requests.size(); ++i) {
        if (i != 0) {
            std::cout << ' ';
        }

        std::cout << requests[i].id << ':'
                  << requests[i].course << ':'
                  << requests[i].priority;
    }

    std::cout << '\n';
}

int main() {
    std::vector<Request> requests;
    std::string command;

    while (std::cin >> command) {
        if (command == "quit") {
            break;
        }

        if (command == "add") {
            int id;
            int course;
            int priority;

            if (!(std::cin >> id >> course >> priority)) {
                std::cout << "error\n";
                break;
            }

            requests.push_back({id, course, priority});

        } else if (command == "print") {
            Print(requests);

        } else if (command == "filter_course") {
            int course;

            if (!(std::cin >> course)) {
                std::cout << "error\n";
                break;
            }

            Filter(requests, IsCourse(course));

        } else if (command == "sort_priority") {
            std::sort(requests.begin(), requests.end(),
                [](const Request& a, const Request& b) {
                    return a.priority > b.priority;
                });

        } else if (command == "filter_priority") {
            int k;

            if (!(std::cin >> k)) {
                std::cout << "error\n";
                break;
            }

            Filter(requests, [k](const Request& request) {
                return request.priority >= k;
            });

        } else {
            std::cout << "error\n";
        }
    }
}