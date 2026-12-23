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
    std::string filePath = "data/data.json";
    void setCompletion(bool value);

public:
    TodoManager();
    void add();
    void remove();
    void list();
    void done();
    void undone();
    void save();
};

int main() {
    std::cout << "------------------" << '\n';
    std::cout << "Welcome to the TodoManager" << '\n';
    std::cout << "------------------" << '\n';

    try {
        TodoManager todoManager;
        while (1) {
            std::string command{};
            std::cout << "add: Add a task" << '\n';
            std::cout << "remove: Remove a task" << '\n';
            std::cout << "list: Show task list" << '\n';
            std::cout << "done: Mark as complete" << '\n';
            std::cout << "undone: Unmark as complete" << '\n';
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
            } else if (command == "undone") {
                todoManager.undone();
            } else if (command == "quit") {
                std::cout << "------------------" << '\n';
                std::cout << "Quit from TodoManager" << '\n';
                std::cout << "------------------" << '\n';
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
    if (!std::filesystem::exists(this->filePath)) {
        std::filesystem::create_directories("data");
        std::ofstream ofs;
        nlohmann::json initJson;
        initJson["taskList"] = nlohmann::json::array();
        ofs.open(this->filePath);
        if (!ofs) {
            throw std::runtime_error("Failed to create file: " + this->filePath);
        }
        ofs << std::setw(4) << initJson;
        ofs.close();
    }
    std::ifstream ifs;
    ifs.open(this->filePath);
    if (!ifs) {
        throw std::runtime_error("Failed to open file for reading: " + this->filePath);
    }
    ifs >> json;
    this->todoList = this->json.at("taskList").get<std::vector<Task>>();
}

void TodoManager::add() {
    Task task;
    bool doLoop = true;
    while (doLoop) {
        std::cout << "Enter a task name: ";
        if (!(std::getline(std::cin, task.taskName))) {
            return;
        }
        if (task.taskName.empty()) {
            std::cout << "------------------" << '\n';
            std::cout << "You cannot set a blank task name" << '\n';
            std::cout << "------------------" << '\n';
            continue;
        }
        std::cout << "Enter a task's description: ";
        std::getline(std::cin, task.description);
        while (1) {
            std::string confirm{};
            std::cout << "Confirm: y/n ";

            if (!(std::getline(std::cin, confirm))) {
                return;
            }

            if (confirm == "y") {
                this->todoList.push_back(task);
                doLoop = false;
                save();
                break;
            } else if (confirm == "n") {
                doLoop = false;
                break;
            } else {
                std::cout << "------------------" << '\n';
                std::cout << "Invalid input" << '\n';
                std::cout << "------------------" << '\n';
                continue;
            }
        }
    }
}

void TodoManager::remove() {
    std::string selectId{};
    int id{};
    if (todoList.empty()) {
        std::cout << "------------------" << '\n';
        std::cout << "No tasks" << '\n';
        std::cout << "------------------" << '\n';
        return;
    }

    list();
    std::cout << "Select Id: ";
    if (!(std::getline(std::cin, selectId))) {
        return;
    }

    try {
        id = std::stoi(selectId);
        static_cast<void>(todoList.at(id));
    } catch (const std::exception&) {
        std::cout << "------------------" << '\n';
        std::cout << "Invalid number" << '\n';
        std::cout << "------------------" << '\n';
        return;
    }

    while (1) {
        std::string confirm{};
        std::cout << "Confirm: y/n ";

        if (!(std::getline(std::cin, confirm))) {
            return;
        }

        if (confirm == "y") {
            this->todoList.erase(todoList.begin() + id);
            save();
            break;
        } else if (confirm == "n") {
            break;
        } else {
            std::cout << "------------------" << '\n';
            std::cout << "Invalid input" << '\n';
            std::cout << "------------------" << '\n';
            continue;
        }
    }
}

void TodoManager::list() {
    if (todoList.empty()) {
        std::cout << "------------------" << '\n';
        std::cout << "No tasks" << '\n';
        std::cout << "------------------" << '\n';
        return;
    }

    std::cout << "------------------" << '\n';
    for (std::size_t i = 0; i < todoList.size(); i++) {
        std::cout << i << ". " << "[" << (todoList.at(i).completion ? "x" : " ") << "]" << " "
                  << todoList.at(i).taskName << " : "
                  << (todoList.at(i).description.empty() ? "-" : todoList.at(i).description) << '\n';
    }
    std::cout << "------------------" << '\n';
}

void TodoManager::done() {
    setCompletion(true);
}

void TodoManager::undone() {
    setCompletion(false);
}

void TodoManager::save() {
    std::ofstream ofs;
    nlohmann::json saveJson;
    saveJson["taskList"] = this->todoList;
    ofs.open(this->filePath);
    if (!ofs) {
        throw std::runtime_error("Failed to open file for writing: " + this->filePath);
    }
    ofs << std::setw(4) << saveJson;
    ofs.close();
    if (!ofs) {
        throw std::runtime_error("Failed to save file: " + this->filePath);
    }
    std::cout << "------------------" << '\n';
    std::cout << "Saved successfully" << '\n';
    std::cout << "------------------" << '\n';
}

void TodoManager::setCompletion(bool value) {
    std::string selectId{};
    if (todoList.empty()) {
        std::cout << "------------------" << '\n';
        std::cout << "No tasks" << '\n';
        std::cout << "------------------" << '\n';
        return;
    }

    list();
    std::cout << "Select Id: ";
    if (!(std::getline(std::cin, selectId))) {
        return;
    }

    try {
        int id = std::stoi(selectId);
        todoList.at(id).completion = value;
    } catch (const std::exception&) {
        std::cout << "------------------" << '\n';
        std::cout << "Invalid number" << '\n';
        std::cout << "------------------" << '\n';
        return;
    }
    save();
}
