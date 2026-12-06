#include<iostream>
#include<string>
#include<vector>
#include<limits>

using namespace std;

// To display interface to the user.
void displayInterface(){
    cout << "==============================" << endl;
    cout << endl;
    cout << "      Task Tracker CLI        " << endl;
    cout << endl;
    cout << "==============================" << endl;
    cout << "\n";
    cout << "What would you like to do?" << endl;
    cout << "\n"
         << "\n";
    cout << "-------------------------------" << endl;
    cout << "1. Add a new task" << endl;
    cout << "2. View all tasks" << endl;
    cout << "3. Update a task" << endl;
    cout << "4. Delete a task" << endl;
    cout << "5. Exit" << endl;
    cout << "-------------------------------" << endl;
    cout << "\n"
         << "\n";
    cout << "Enter your choice (1-5): ";
}

// Defing a struct to represent a task.
struct Task{
    int id;
    string taskTitle;
    bool status;
};

// declaring a static int to track the id of the task.
static int taskId = 1;

vector<Task> tasks;

void addTask(){
    Task t;
    cout << "Enter task title: ";
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    getline(cin , t.taskTitle);
    if(t.taskTitle.empty()){
        cout << "Task title cannot be empty. Please try again." << endl;
        return;
    }
    t.id = taskId++;
    t.status = false;
    tasks.push_back(t);
    cout << "Task added successfully!" << endl;
    cout << "Task ID: " << t.id << endl;
}

void viewTasks(){
    if(tasks.empty()){
        cout << "No tasks available." << endl;
        return;
    }
    cout << "========= YOUR TASKS =========" << endl;
    cout << "Total Tasks: " << tasks.size() << endl;
    for(const Task& t : tasks){
        cout << "-------------------------------" << endl;
        cout << "Task ID: " << t.id << endl;
        cout << "Task Title: " << t.taskTitle << endl;
        cout << "Status: " << (t.status ? "Completed" : "Pending") << endl;
        cout << "-------------------------------" << endl;
    }
}

void updateTask(){
    if(tasks.empty()){
        cout << "No tasks available to update." << endl;
        return;
    }
    int id;
    cout << "Enter the Task ID to update: ";
    cin >> id;
    for(Task& t : tasks){
        if(t.id == id){
            cout << "Choose what to update:" << endl;
            cout << "1. Update Task Title" << endl;
            cout << "2. Update Task Status" << endl;
            int choice;
            cin >> choice;
            switch(choice){
                case 1: {
                    cout << "Enter new task title: ";
                    string newTitle;
                    cin.ignore(numeric_limits<streamsize>::max(), '\n');
                    getline(cin , newTitle);
                    if(newTitle.empty()){
                        cout << "Task title cannot be empty. Please try again." << endl;
                        return;
                    }
                    t.taskTitle = newTitle;
                    cout << "Task title updated successfully!" << endl;
                    break;
                }
                case 2: {
                    cout << "Enter new status (0 for Pending, 1 for Completed): ";
                    int status;
                    cin >> status;
                    if(status != 0 && status != 1){
                        cout << "Invalid status. Please try again." << endl;
                        return;
                    }
                    t.status = (status == 1);
                    cout << "Task status updated successfully!" << endl;
                    break;
                }
                default:
                    cout << "Invalid choice. Please try again." << endl;
            }
            return;
        }
    }
    cout << "Task with ID " << id << " not found." << endl;
}

void deleteTask(){
    if(tasks.empty()){
        cout << "No tasks available to delete." << endl;
        return;
    }
    int id;
    cout << "Enter the Task ID to delete: ";
    cin >> id;
    for(auto it = tasks.begin(); it != tasks.end(); ++it){
        if(it->id == id){
            tasks.erase(it);
            cout << "Task deleted successfully!" << endl;
            return;
        }
    }
    cout << "Task with ID " << id << " not found." << endl;
}

int main(){
    while(true){
        displayInterface();
        int choice;
        cin >> choice;
        switch(choice){
            case 1:
                addTask();
                break;
            case 2:
                viewTasks();
                break;
            case 3:
                updateTask();
                break;
            case 4:
                deleteTask();
                break;
            case 5:
                cout << "Exiting the Task Tracker. Goodbye!" << endl;
                return 0;
            default:
                cout << "Invalid choice. Please try again." << endl;
        }
    }
    return 0;
}
