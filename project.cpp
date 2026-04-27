#include <iostream>
#include <vector>
#include <fstream>
#include <sstream>
#include <algorithm>

using namespace std;

class Task
{
private:
    int id;
    string title;
    string description;
    string priority;
    bool completed;

public:
    Task() : id(0), title(""), description(""), priority("Low"), completed(false) {}

    Task(int id, string title, string description, string priority, bool completed = false)
    {
        this->id = id;
        this->title = title;
        this->description = description;
        this->priority = priority;
        this->completed = completed;
    }

    int getId() const
    {
        return id;
    }

    string getTitle() const
    {
        return title;
    }

    string getDescription() const
    {
        return description;
    }

    string getPriority() const
    {
        return priority;
    }

    bool isCompleted() const
    {
        return completed;
    }

    void setTitle(string title)
    {
        this->title = title;
    }

    void setDescription(string description)
    {
        this->description = description;
    }

    void setPriority(string priority)
    {
        this->priority = priority;
    }

    void markCompleted()
    {
        completed = true;
    }

    void markPending()
    {
        completed = false;
    }

    void display() const
    {
        cout << "----------------------------------------" << endl;
        cout << "Task ID      : " << id << endl;
        cout << "Title        : " << title << endl;
        cout << "Description  : " << description << endl;
        cout << "Priority     : " << priority << endl;
        cout << "Status       : " << (completed ? "Completed" : "Pending") << endl;
    }

    string toFileString() const
    {
        return to_string(id) + "|" + title + "|" + description + "|" + priority + "|" + (completed ? "1" : "0");
    }
};

class TaskManager
{
private:
    vector<Task> tasks;
    int nextId;

    int getPriorityValue(const string &priority) const
    {
        if (priority == "High" || priority == "high")
            return 1;
        if (priority == "Medium" || priority == "medium")
            return 2;
        return 3;
    }

public:
    TaskManager()
    {
        nextId = 1;
    }

    void loadFromFile()
    {
        ifstream file("tasks.txt");
        if (!file)
        {
            return;
        }

        tasks.clear();
        string line;
        int maxId = 0;

        while (getline(file, line))
        {
            stringstream ss(line);
            string idStr, title, description, priority, completedStr;

            getline(ss, idStr, '|');
            getline(ss, title, '|');
            getline(ss, description, '|');
            getline(ss, priority, '|');
            getline(ss, completedStr, '|');

            if (!idStr.empty())
            {
                int id = stoi(idStr);
                bool completed = (completedStr == "1");

                tasks.push_back(Task(id, title, description, priority, completed));

                if (id > maxId)
                {
                    maxId = id;
                }
            }
        }

        nextId = maxId + 1;
        file.close();
    }

    void saveToFile()
    {
        ofstream file("tasks.txt");
        if (!file)
        {
            cout << "Error: Unable to save tasks to file." << endl;
            return;
        }

        for (const Task &task : tasks)
        {
            file << task.toFileString() << endl;
        }

        file.close();
    }

    void addTask()
    {
        string title, description, priority;

        cin.ignore();
        cout << "Enter task title: ";
        getline(cin, title);

        cout << "Enter task description: ";
        getline(cin, description);

        cout << "Enter priority (High/Medium/Low): ";
        getline(cin, priority);

        if (priority != "High" && priority != "Medium" && priority != "Low" &&
            priority != "high" && priority != "medium" && priority != "low")
        {
            cout << "Invalid priority. Setting default priority to Low." << endl;
            priority = "Low";
        }
        else
        {
            if (priority == "high")
                priority = "High";
            else if (priority == "medium")
                priority = "Medium";
            else if (priority == "low")
                priority = "Low";
        }

        Task newTask(nextId, title, description, priority, false);
        tasks.push_back(newTask);
        nextId++;

        saveToFile();
        cout << "Task added successfully." << endl;
    }

    void viewTasks()
    {
        if (tasks.empty())
        {
            cout << "No tasks available." << endl;
            return;
        }

        vector<Task> sortedTasks = tasks;

        sort(sortedTasks.begin(), sortedTasks.end(), [this](const Task &a, const Task &b)
             {
                 int p1 = getPriorityValue(a.getPriority());
                 int p2 = getPriorityValue(b.getPriority());

                 if (p1 == p2)
                     return a.getId() < b.getId();

                 return p1 < p2; });

        cout << "\n===== Task List (Sorted by Priority) =====" << endl;
        for (const Task &task : sortedTasks)
        {
            task.display();
        }
        cout << "----------------------------------------" << endl;
    }

    void markTaskCompleted()
    {
        if (tasks.empty())
        {
            cout << "No tasks available." << endl;
            return;
        }

        int id;
        cout << "Enter task ID to mark as completed: ";
        cin >> id;

        bool found = false;

        for (Task &task : tasks)
        {
            if (task.getId() == id)
            {
                task.markCompleted();
                found = true;
                saveToFile();
                cout << "Task marked as completed." << endl;
                break;
            }
        }

        if (!found)
        {
            cout << "Task ID not found." << endl;
        }
    }

    void deleteTask()
    {
        if (tasks.empty())
        {
            cout << "No tasks available." << endl;
            return;
        }

        int id;
        cout << "Enter task ID to delete: ";
        cin >> id;

        auto it = remove_if(tasks.begin(), tasks.end(), [id](const Task &task)
                            { return task.getId() == id; });

        if (it != tasks.end())
        {
            tasks.erase(it, tasks.end());
            saveToFile();
            cout << "Task deleted successfully." << endl;
        }
        else
        {
            cout << "Task ID not found." << endl;
        }
    }

    void editTask()
    {
        if (tasks.empty())
        {
            cout << "No tasks available." << endl;
            return;
        }

        int id;
        cout << "Enter task ID to edit: ";
        cin >> id;
        cin.ignore();

        bool found = false;

        for (Task &task : tasks)
        {
            if (task.getId() == id)
            {
                string newTitle, newDescription, newPriority;

                cout << "Enter new title: ";
                getline(cin, newTitle);

                cout << "Enter new description: ";
                getline(cin, newDescription);

                cout << "Enter new priority (High/Medium/Low): ";
                getline(cin, newPriority);

                if (newPriority != "High" && newPriority != "Medium" && newPriority != "Low" &&
                    newPriority != "high" && newPriority != "medium" && newPriority != "low")
                {
                    cout << "Invalid priority. Keeping old priority." << endl;
                    newPriority = task.getPriority();
                }
                else
                {
                    if (newPriority == "high")
                        newPriority = "High";
                    else if (newPriority == "medium")
                        newPriority = "Medium";
                    else if (newPriority == "low")
                        newPriority = "Low";
                }

                task.setTitle(newTitle);
                task.setDescription(newDescription);
                task.setPriority(newPriority);

                found = true;
                saveToFile();
                cout << "Task updated successfully." << endl;
                break;
            }
        }

        if (!found)
        {
            cout << "Task ID not found." << endl;
        }
    }

    void showCompletedTasks()
    {
        bool found = false;
        cout << "\n===== Completed Tasks =====" << endl;

        for (const Task &task : tasks)
        {
            if (task.isCompleted())
            {
                task.display();
                found = true;
            }
        }

        if (!found)
        {
            cout << "No completed tasks found." << endl;
        }
    }

    void showPendingTasks()
    {
        bool found = false;
        cout << "\n===== Pending Tasks =====" << endl;

        for (const Task &task : tasks)
        {
            if (!task.isCompleted())
            {
                task.display();
                found = true;
            }
        }

        if (!found)
        {
            cout << "No pending tasks found." << endl;
        }
    }
};

int main()
{
    TaskManager manager;
    manager.loadFromFile();

    int choice;

    do
    {
        cout << "\n========== Smart To-Do List ==========" << endl;
        cout << "1. Add Task" << endl;
        cout << "2. View All Tasks" << endl;
        cout << "3. Mark Task as Completed" << endl;
        cout << "4. Delete Task" << endl;
        cout << "5. Edit Task" << endl;
        cout << "6. Show Completed Tasks" << endl;
        cout << "7. Show Pending Tasks" << endl;
        cout << "8. Exit" << endl;
        cout << "Enter your choice: ";
        cin >> choice;

        switch (choice)
        {
        case 1:
            manager.addTask();
            break;
        case 2:
            manager.viewTasks();
            break;
        case 3:
            manager.markTaskCompleted();
            break;
        case 4:
            manager.deleteTask();
            break;
        case 5:
            manager.editTask();
            break;
        case 6:
            manager.showCompletedTasks();
            break;
        case 7:
            manager.showPendingTasks();
            break;
        case 8:
            cout << "Exiting program..." << endl;
            break;
        default:
            cout << "Invalid choice. Please try again." << endl;
        }

    } while (choice != 8);

    return 0;
}
