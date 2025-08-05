#include <iostream>
#include <fstream>
#include <vector>
using namespace std;

class Task {
public:
    string title;
    bool completed;

    Task(string t, bool c = false) {
        title = t;
        completed = c;
    }

    void markCompleted() {
        completed = true;
    }

    void display(int index) {
        cout << index + 1 << ". " << title;
        if (completed) cout << " [Completed]";
        cout << endl;
    }
};

// Function to display tasks
void displayTasks(vector<Task>& tasks, bool showCompleted) {
    for (int i = 0; i < tasks.size(); ++i) {
        if (tasks[i].completed == showCompleted) {
            tasks[i].display(i);
        }
    }
}

// Function to save tasks to file
void saveTasksToFile(vector<Task>& tasks, const string& filename) {
    ofstream file(filename);
    for (Task& task : tasks) {
        file << task.title << "," << task.completed << endl;
    }
    file.close();
}

// Function to load tasks from file
void loadTasksFromFile(vector<Task>& tasks, const string& filename) {
    ifstream file(filename);
    string line;
    while (getline(file, line)) {
        size_t commaPos = line.find(',');
        string title = line.substr(0, commaPos);
        bool completed = (line.substr(commaPos + 1) == "1");
        tasks.push_back(Task(title, completed));
    }
    file.close();
}

int main() {
    vector<Task> tasks;
    string filename = "tasks.txt";
    loadTasksFromFile(tasks, filename);

    int choice;
    do {
        cout << "\n==== TO-DO LIST ====\n";
        cout << "1. Add Task\n";
        cout << "2. Mark Task as Completed\n";
        cout << "3. View Pending Tasks\n";
        cout << "4. View Completed Tasks\n";
        cout << "5. Save and Exit\n";
        cout << "Enter your choice: ";
        cin >> choice;
        cin.ignore();

        if (choice == 1) {
            string title;
            cout << "Enter task title: ";
            getline(cin, title);
            tasks.push_back(Task(title));
            cout << "Task added!\n";
        } else if (choice == 2) {
            int num;
            cout << "Enter task number to mark completed: ";
            cin >> num;
            if (num >= 1 && num <= tasks.size()) {
                tasks[num - 1].markCompleted();
                cout << "Task marked as completed.\n";
            } else {
                cout << "Invalid task number.\n";
            }
        } else if (choice == 3) {
            cout << "\n--- Pending Tasks ---\n";
            displayTasks(tasks, false);
        } else if (choice == 4) {
            cout << "\n--- Completed Tasks ---\n";
            displayTasks(tasks, true);
        } else if (choice == 5) {
            saveTasksToFile(tasks, filename);
            cout << "Tasks saved. Exiting...\n";
        } else {
            cout << "Invalid choice.\n";
        }

    } while (choice != 5);

    return 0;
}
