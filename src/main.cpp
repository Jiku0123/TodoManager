#include <filesystem>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <limits>
#include <nlohmann/json.hpp>
#include <stdexcept>
#include <string>
#include <vector>

struct Task {
    std::string taskName;
    std::string description;
    bool completion = false;
};

NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE(Task, taskName, description, completion)

class TodoManager {
private:
    std::vector<Task> todoList;
    nlohmann::json json;

public:
    TodoManager();
    void add();
    void remove();
    void list();
    void done();
    void save();
};

int main() {
    std::cout << "Welcome to the TodoManager" << '\n';

    try {
        TodoManager todoManager;
        while (1) {
            std::string command{};
            std::cout << "add: Add a task" << '\n';
            std::cout << "remove: Remove a task" << '\n';
            std::cout << "list: Show task list" << '\n';
            std::cout << "done: Mark as complete" << '\n';
            std::cout << "quit: Quit from this program" << '\n';
            std::cout << "Select Control: ";
            if (!(std::cin >> command)) {
                break;
            }
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            if (command == "add") {
                todoManager.add();
            } else if (command == "remove") {
                todoManager.remove();
            } else if (command == "list") {
                todoManager.list();
            } else if (command == "done") {
                todoManager.done();
            } else if (command == "quit") {
                std::cout << "Quit from TodoManager" << '\n';
                return 0;
            } else {
                continue;
            }
        }
    } catch (const std::exception& e) {
        std::cerr << e.what() << '\n';
        return 1;
    }

    return 0;
}

TodoManager::TodoManager() {
    std::string filePath = "data/data.json";
    if (!std::filesystem::exists(filePath)) {
        std::filesystem::create_directories("data");
        std::ofstream ofs;
        nlohmann::json initJson;
        initJson["taskList"] = nlohmann::json::array();
        ofs.open(filePath);
        if (!ofs) {
            throw std::runtime_error("Failed to create file: " + filePath);
        }
        ofs << std::setw(4) << initJson;
        ofs.close();
    }
    std::ifstream ifs;
    ifs.open(filePath);
    if (!ifs) {
        throw std::runtime_error("Failed to open file for reading: " + filePath);
    }
    ifs >> json;
    this->todoList = this->json.at("taskList").get<std::vector<Task>>();
}

void TodoManager::add() {
}

void TodoManager::remove() {
}

void TodoManager::list() {
}

void TodoManager::done() {
}

void TodoManager::save() {
}
