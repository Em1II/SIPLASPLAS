// Своя команда: filter_min_priority k — оставить только заявки с priority >= k.
// Реализована через лямбду с захватом k и общую функцию ApplyFilter (std::function).

#include <algorithm>
#include <functional>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>

using std::vector;

struct Request {
    int id;
    int course;
    int priority;
};

class IsCourse {
public:
    explicit IsCourse(int course) : course_(course) {}
    bool operator()(const Request& r) const { return r.course == course_; }

private:
    int course_;
};

void Print(const vector<Request>& requests) {
    if (requests.empty()) {
        std::cout << "(empty)\n";
        return;
    }
    bool first = true;
    std::for_each(requests.begin(), requests.end(), [&first](const Request& req) {
        if (!first) std::cout << ' ';
        first = false;
        std::cout << req.id << ':' << req.course << ':' << req.priority;
    });
    std::cout << '\n';
}

void ApplyFilter(vector<Request>& requests, const std::function<bool(const Request&)>& pred) {
    requests.erase(
        std::remove_if(requests.begin(), requests.end(), [&pred](const Request& req) { return !pred(req); }),
        requests.end());
}

int main() {
    vector<Request> requests;
    auto by_priority_desc = [](const Request& a, const Request& b) {
        return a.priority > b.priority;
    };
    std::string line;
    while (std::getline(std::cin, line)) {
        std::istringstream in(line);
        std::string cmd;
        if (!(in >> cmd)) {
            continue;
        }
        if (cmd == "add") {
            Request r;
            if (in >> r.id >> r.course >> r.priority) {
                requests.push_back(r);
            } else {
                std::cout << "error\n";
            }
        } else if (cmd == "print") {
            Print(requests);
        } else if (cmd == "filter_course") {
            int c;
            if (in >> c) {
                ApplyFilter(requests, IsCourse(c));
            } else {
                std::cout << "error\n";
            }
        } else if (cmd == "sort_priority") {
            std::sort(requests.begin(), requests.end(), by_priority_desc);
        } else if (cmd == "filter_min_priority") {
            int k;
            if (in >> k) {
                ApplyFilter(requests, [k](const Request& r) { return r.priority >= k; });
            } else {
                std::cout << "error\n";
            }
        } else if (cmd == "quit") {
            break;
        } else {
            std::cout << "error\n";
        }
    }
    return 0;
}