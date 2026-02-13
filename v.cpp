#include <iostream>
#include <vector>
#include <algorithm>
#include <ctime>

using namespace std;

class Task {
protected:
    string title;
    string description;
    bool isDone;
    string creationDate;
    string deadline;
    int priority;
public:
    Task(string t, string d, string cDate, string dl, int p)
        : title(t),
         description(d),
          creationDate(cDate),
          deadline(dl),
           priority(p), 
           isDone(false) {}

    virtual ~Task() {}

    void markDone()
     { isDone = true; }
    void markUndone()
     { isDone = false; }

    bool getStatus() const
     { return isDone; }
    string getDeadline() const { return deadline; }
    int getPriority() const { return priority; }

    bool isOverdue() const {
        time_t now = time(0);
        tm* ltm = localtime(&now);

        string today = to_string(1900 + ltm->tm_year) + "-" +
                       (1 + ltm->tm_mon < 10 ? "0" : "") +
                       to_string(1 + ltm->tm_mon) + "-" +
                       (ltm->tm_mday < 10 ? "0" : "") +
                       to_string(ltm->tm_mday);

        return (!isDone && deadline < today);
    }

    virtual void display() const {
        cout << "Title: " << title << endl;
        cout << "Description: " << description << endl;
        cout << "Created: " << creationDate << endl;
        cout << "Deadline: " << deadline << endl;

        cout << "Priority: ";
        if (priority == 1) cout << "Low";
        else if (priority == 2) cout << "Medium";
        else if (priority == 3) cout << "High";

        cout << endl;
        cout << "Status: " << (isDone ? "Done" : "Not Done") << endl;
        cout << "---------------------------\n";
    }
};

class TodoList {
private:
    vector<Task*> tasks;

public:
    ~TodoList() {
        for (Task* t : tasks)
            delete t;
    }

    void addTask(Task* task) {
        tasks.push_back(task);
    }

    void showAll() const {
        if (tasks.empty()) {
            cout << "No tasks available.\n";
            return;
        }

        for (size_t i = 0; i < tasks.size(); i++) {
            cout << "Task #" << i + 1 << endl;
            tasks[i]->display();
        }
    }

    void showCompleted() const {
        for (Task* t : tasks)
            if (t->getStatus())
                t->display();
    }

    void showPending() const {
        for (Task* t : tasks)
            if (!t->getStatus())
                t->display();
    }

    void showOverdue() const {
        for (Task* t : tasks)
            if (t->isOverdue())
                t->display();
    }

    void changeStatus(int index) {
        if (index >= 0 && index < tasks.size()) {
            if (tasks[index]->getStatus())
                tasks[index]->markUndone();
            else
                tasks[index]->markDone();
        } else {
            cout << "Invalid task number!\n";
        }
    }

    void deleteTask(int index) {
        if (index >= 0 && index < tasks.size()) {
            delete tasks[index];
            tasks.erase(tasks.begin() + index);
        } else {
            cout << "Invalid task number!\n";
        }
    }

    void sortByPriority() {
        sort(tasks.begin(), tasks.end(),
             [](Task* a, Task* b) {
                 return a->getPriority() > b->getPriority();
             });
        cout << "Sorted by priority.\n";
    }

    void sortByDeadline() {
        sort(tasks.begin(), tasks.end(),
             [](Task* a, Task* b) {
                 return a->getDeadline() < b->getDeadline();
             });
        cout << "Sorted by deadline.\n";
    }
};

int main() {
    TodoList list;
    int choice;

    while (true) {
        cout << "\n";
cout << "\033[35m";
cout << "====== TODO LIST MENU ======\n";
cout << "\033[0m";
        cout << "1. Add Task"<<endl;
        cout << "2. Show All Tasks"<<endl;
        cout << "3. Show Completed Tasks"<<endl;
        cout << "4. Show Pending Tasks"<<endl;
        cout << "5. Show Overdue Tasks"<<endl;
        cout << "6. Change Task Status"<<endl;
        cout << "7. Delete Task"<<endl;
        cout << "8. Sort By Priority"<<endl;
        cout << "9. Sort By Deadline"<<endl;
        cout << "10. Exit"<<endl;
        cout << "Choose: ";
        cin >> choice;
        cin.ignore();

        if (choice == 1) {
            string title, desc, cDate, deadline;
            int pr;

            cout << "Title: ";
            getline(cin, title);

            cout << "Description: ";
            getline(cin, desc);

            cout << "Creation Date (YYYY-MM-DD): ";
            getline(cin, cDate);

            cout << "Deadline (YYYY-MM-DD): ";
            getline(cin, deadline);

            cout << "Priority (1=Low, 2=Medium, 3=High): ";
            cin >> pr;

            while (pr < 1 || pr > 3) {
                cout << "Invalid! Enter 1-3: ";
                cin >> pr;
            }

            list.addTask(new Task(title, desc, cDate, deadline, pr));
            cout << "Task added successfully!\n";
        }
        else if (choice == 2)
            list.showAll();
        else if (choice == 3)
            list.showCompleted();
        else if (choice == 4)
            list.showPending();
        else if (choice == 5)
            list.showOverdue();
        else if (choice == 6) {
            int index;
            cout << "Task number: ";
            cin >> index;
            list.changeStatus(index - 1);
        }
        else if (choice == 7) {
            int index;
            cout << "Task number: ";
            cin >> index;
            list.deleteTask(index - 1);
        }
        else if (choice == 8)
            list.sortByPriority();
        else if (choice == 9)
            list.sortByDeadline();
        else if (choice == 10)
            break;
        else
            cout << "Invalid choice!\n";
    }

    return 0;
}
/*Sahar Farahzad-Asma Amini*/