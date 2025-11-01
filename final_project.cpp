#include <iostream>
#include <string>
using namespace std;

class Task
{
private:
    string description ;
    bool isDone ;


public:
    Task(string &desc, int pr = 3)
    {
        description = desc ;
        isDone = false ;

    }

    ~Task() {}

    void markComplete()
    {
        isDone = true ;
    }

    bool done()
    {
        return isDone ;
    }

    string getDescription()
    {
        return description ;
    }

} ;

struct Node
{
    Task* task ;
    Node* next ;
    int priority ;

    Node(Task* t)
    {
        task = t ;
        next = nullptr ;
    }
} ;


class TaskList
{
private:
    Node* head ;
    Node* tail ;
    int size ;

public:
    TaskList()
    {
        head = nullptr ;
        tail = nullptr ;
        size = 0 ;
    }

    ~TaskList()
    {
        Node* cur = head ;
        while (cur)
        {
            Node* tmp = cur ;
            cur = cur->next ;
            delete tmp->task ;
            delete tmp ;
        }
    }

    void addTask ( string &desc , int pr = 3 )
    {
        Task* t = new Task(desc, pr) ;
        Node* n = new Node(t) ;
        n->priority = pr ;

        if (!head)
        {
            head = tail = n ;
        }
        else if ( n->priority <= head -> priority )
        {
            n -> next = head ;
            head = n ;
        }

        else if ( n->priority >= tail -> priority )
        {
            tail -> next = n ;
            tail = n ;
        }
        else
        {
            Node* prv ;
            prv = head ;
            Node * tmp ;
            tmp = head -> next ;

            while ( tmp && n -> priority <= tmp -> priority )
            {
                prv = tmp ;
                tmp = tmp -> next ;
            }

            prv -> next = n  ;
            n -> next = tmp ;

            if ( !tmp ) tail = n ;
        }

        size++ ;
    }

    void viewTasks()
    {
        if (!head)
        {
            cout << "No tasks available.\n" ;
            return ;
        }

        Node* cur = head ;
        int idx = 1 ;

        while (cur)
        {
            cout << idx << ". " ;
            if (cur->task->done())
            {
                cout << "[DONE] " ;
            }

            else
            {
                cout << "[ ] " ;
            }
            cout << cur->task->getDescription() ;
            cout << " (Priority: " << cur-> priority << ")" ;
            cout << "\n" ;
            cur = cur->next ;

            idx++ ;
        }
    }

    bool markCompleteByIndex(int index)
    {
        if (index < 1 || index > size) return false ;

        Node* cur = head ;
        int idx = 1 ;

        while (cur && idx < index)
        {
            cur = cur->next ;
            idx++ ;
        }

        if (cur)
        {
            cur->task->markComplete();
            return true ;
        }

        return false ;
    }

    bool deleteByIndex(int index)
    {
        if (index < 1 || index > size) return false;

        Node* cur = head;
        Node* prev = nullptr;
        int idx = 1;

        while (cur && idx < index)
        {
            prev = cur;
            cur = cur->next;
            idx++;
        }

        if (!cur) return false;

        if (cur == head)
        {
            head = head->next;
            if (!head) tail = nullptr;
        }
        else
        {
            prev->next = cur->next;
            if (cur == tail)
            {
                tail = prev;
            }
        }

        delete cur->task;
        delete cur;
        size--;
        return true;
    }

    int prsorting (int &head , int lssize)
    {
        int left ;
        int right ;
    }

    int getSize() { return size; }
};

int main()
{
    TaskList list;
    while (true)
    {
        cout << "<<<<<<< Smart Task Manager >>>>>>>\n";
        cout << "1- Add Task\n";
        cout << "2- View Tasks\n";
        cout << "3- Mark Task as Complete\n";
        cout << "4- Delete Task\n";
        cout << "5- Exit\n";
        cout << "Enter your choice: ";

        int choice;
        if (!(cin >> choice))
        {
            cin.clear();
            cin.ignore(10000, '\n');
            cout << "Invalid input. Try again.\n";
            continue;
        }

        cin.ignore(10000, '\n');

        if (choice == 1)
        {
            string desc ;
            while (true)
            {
                cout << "Enter task description: " ;
                getline( cin , desc ) ;

                bool hasLetter = false ;

                for ( char c : desc )
                {
                    if ( isalpha(c) )
                    {
                        hasLetter = true ;
                        break ;
                    }
                }

                if ( !hasLetter )
                {
                    cout << "Invalid description. Must contain at least one letter.\n" ;
                    continue ;
                }
                break ;
            }


            cout << "Enter priority (1-5, default 3): " ;
            string prStr ;
            int pr ;
            while (true)
            {
                getline(cin, prStr) ;

                if (prStr.empty())
                {
                    pr = 3 ;
                    break ;
                }

                bool allDigits = true ;
                for (char c : prStr)
                {
                    if (c < '0' || c > '9')
                    {
                        allDigits = false ;
                        break ;
                    }
                }

                if (!allDigits)
                {
                    cout << "Invalid priority. Please enter numbers only.\n" ;
                    cout << "Enter the number again: " ;
                    continue ;
                }

                try
                {
                    pr = stoi(prStr) ;
                }
                catch (...)
                {
                    cout << "Invalid number. Enter the number again: " ;
                    continue ;
                }

                if (pr < 1 || pr > 5)
                {
                    cout << "Invalid priority. Default (3) selected.\n" ;
                    pr = 3 ;
                    break ;
                }

                break ;
            }

            list.addTask(desc, pr) ;
            cout << "Task added.\n" ;

        }
        else if (choice == 2)
        {
            cout << "\nCurrent Tasks:\n";
            list.viewTasks();
        }
        else if (choice == 3)
        {
            cout << "\nCurrent Tasks:\n";
            list.viewTasks();

            if (list.getSize() == 0)
            {
                cout << "No tasks to mark.\n";
                continue;
            }

            cout << "Enter task number to mark as complete: " ;
            string idxStr ;
            int idx ;
            while (true)
            {
                getline(cin, idxStr) ;
                if (idxStr.empty())
                {
                    cout << "Invalid input. Please enter numbers only.\n" ;
                    cout << "Enter task number to mark as complete: " ;
                    continue ;
                }
                bool allDigits = true ;
                for (char c : idxStr)
                {
                    if (c < '0' || c > '9')
                    {
                        allDigits = false ;
                        break ;
                    }
                }

                if (!allDigits)
                {
                    cout << "Invalid input. Please enter numbers only.\n" ;
                    cout << "Enter task number to mark as complete: " ;
                    continue ;
                }

                try
                {
                    idx = stoi(idxStr);
                }

                catch (...)
                {
                    cout << "Invalid number. Enter the number again: " ;
                    continue ;
                }

                if (idx < 1 || idx > list.getSize())
                {
                    cout << "Invalid task number. Enter a number between 1 and " << list.getSize() << ":\n" ;
                    cout << "Enter task number to mark as complete: " ;
                    continue ;
                }
                break ;
            }
            if (list.markCompleteByIndex(idx))
            {
                cout << "Task marked as complete.\n" ;
            }
            else
            {
                cout << "Invalid task number.\n" ;
            }

        }
        else if (choice == 4)
        {
            cout << "\nCurrent Tasks:\n";
            list.viewTasks();
            if (list.getSize() == 0)
            {
                cout << "No tasks to delete.\n";
                continue;
            }

            cout << "Enter task number to delete: " ;
            string idxStr ;
            int idx ;
            while (true)
            {
                getline(cin, idxStr) ;
                if (idxStr.empty())
                {
                    cout << "Invalid input. Please enter numbers only.\n" ;
                    cout << "Enter task number to delete: " ;
                    continue ;
                }

                bool allDigits = true ;
                for (char c : idxStr)
                {
                    if (c < '0' || c > '9')
                    {
                        allDigits = false ;
                        break ;
                    }
                }

                if (!allDigits)
                {
                    cout << "Invalid input. Please enter numbers only.\n" ;
                    cout << "Enter task number to delete: " ;
                    continue ;
                }

                try
                {
                    idx = stoi(idxStr) ;
                }

                catch (...)
                {
                    cout << "Invalid number. Enter the number again: " ;
                    continue ;
                }

                if (idx < 1 || idx > list.getSize())
                {
                    cout << "Invalid task number. Enter a number between 1 and " << list.getSize() << ":\n" ;
                    cout << "Enter task number to delete: " ;
                    continue ;
                }

                break ;
            }

            if (list.deleteByIndex(idx))
            {
                cout << "Task deleted.\n" ;
            }

            else
            {
                cout << "Invalid task number.\n";
            }

        }
        else if (choice == 5)
        {
            cout << "Goodbye!\n";
            break;
        }
        else
        {
            cout << "Unknown choice.\n";
        }
    }
    return 0;
}
