// Своя команда: average — печатает средний балл по всем записям.
// Если журнал пуст, бросает StateError("nothing to average").

#include <exception>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>

using Args = std::vector<std::string>;

class LabError : public std::exception {
private:
    std::string msg_;

public:
    explicit LabError(const std::string& m) : msg_(m) {}
    const char* what() const noexcept override { return msg_.c_str(); }
};

class ParseError : public LabError {
public:
    explicit ParseError(const std::string& m) : LabError(m) {}
};

class RangeError : public LabError {
public:
    RangeError() : LabError("score out of range") {}
};

class StateError : public LabError {
public:
    explicit StateError(const std::string& m) : LabError(m) {}
};

static int ToInt(const std::string& s) {
    try {
        std::size_t pos = 0;
        int v = std::stoi(s, &pos);
        if (pos != s.size()) {
            throw ParseError("");
        }
        return v;
    } catch (...) {
        throw ParseError("bad integer: " + s);
    }
}

struct Info {
    std::string id;
    int score;
};

class LabList {
private:
    std::vector<Info> lab_list_;

public:
    void Add(const std::string& id, int score) {
        if (score < 0 || score > 10) {
            throw RangeError();
        }
        lab_list_.push_back({id, score});
    }

    void Undo() {
        if (lab_list_.empty()) {
            throw StateError("nothing to undo");
        }
        lab_list_.pop_back();
    }

    const std::vector<Info>& List() const {
        return lab_list_;
    }

    double Avg() const {
        if (lab_list_.empty()) {
            throw StateError("nothing to average");
        }
        double sum = 0;
        for (const Info& i : lab_list_) {
            sum += i.score;
        }
        return sum / static_cast<double>(lab_list_.size());
    }
};

static void Need(const Args& a, std::size_t target_size) {
    if (a.size() != target_size) {
        throw ParseError("wrong number of arguments");
    }
}

static bool Execute(LabList& lst, const Args& args) {
    const std::string& cmd = args[0];

    if (cmd == "stop") {
        Need(args, 1);
        return false;
    } else if (cmd == "add") {
        Need(args, 3);
        lst.Add(args[1], ToInt(args[2]));
    } else if (cmd == "undo") {
        Need(args, 1);
        lst.Undo();
    } else if (cmd == "list") {
        Need(args, 1);
        const std::vector<Info>& items = lst.List();
        if (items.empty()) {
            std::cout << "(empty)\n";
        } else {
            for (std::size_t i = 0; i < items.size(); ++i) {
                if (i) std::cout << ' ';
                std::cout << items[i].id << ':' << items[i].score;
            }
            std::cout << '\n';
        }
    } else if (cmd == "average") {
        Need(args, 1);
        std::cout << lst.Avg() << "\n";
    } else {
        throw ParseError("unknown command");
    }
    return true;
}

int main() {
    LabList lst;
    std::string line;
    while (std::getline(std::cin, line)) {
        std::istringstream iss(line);
        Args args;
        for (std::string t; iss >> t;) args.push_back(t);
        if (args.empty()) {
            continue;
        }
        try {
            if (!Execute(lst, args)) {
                break;
            }
        } catch (const std::exception& e) {
            std::cout << "error: " << e.what() << "\n";
        }
    }
    return 0;
}
