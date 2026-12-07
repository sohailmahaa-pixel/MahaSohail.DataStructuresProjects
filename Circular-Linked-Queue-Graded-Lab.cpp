
#include <iostream>
using namespace std;

struct Node
{
    int ID;
    string name;
    string issue;
    string priority;
    int counter;
    Node* next;
};

class CircularLinkedQueue
{
private:
    Node* front;
    Node* rear;

public:

    CircularLinkedQueue()
    {
        front = NULL;
        rear = NULL;
    }

    bool IsEmpty()
    {
        if (front == NULL)
            return true;
        else
            return false;
    }

    void AddStudent(int sid, string n, string iss, string pr)
    {
        Node* newNode = new Node;

        newNode->ID = sid;
        newNode->name = n;
        newNode->issue = iss;
        newNode->priority = pr;

        if (IsEmpty())
        {
            front = newNode;
            rear = newNode;

            rear->next = front;
        }
        else if (newNode->priority == "routine")
        {
            newNode->next = front;
            rear->next = newNode;
            rear = newNode;
        }
        else if (newNode->priority == "urgent")
        {
            Node* prev = rear;
            Node* temp = front->next;

            newNode->next = temp;
            front->next = newNode;
            front = newNode;
            rear = prev;
        }

        cout << "Student Added! " << endl;
    }
    void ServeStudent()
    {
        if (IsEmpty())
        {
            cout << "Queue is Empty!" << endl;
        }
        else
        {
            Node* temp = front;

            cout << "Served Student ID: " << front->ID << endl;

            if (front == rear)
            {
                front = NULL;
                rear = NULL;
            }
            else
            {
                front = front->next;
                rear->next = front;
            }

            delete temp;
        }
    }

    void PeekNext()
    {
        if (IsEmpty())
        {
            cout << "Queue is Empty!" << endl;
        }
        else
        {
            cout << "Student ID: " << front->name << endl;
            cout << "Student Name: " << front->ID << endl;
            cout << "Student's Issue: " << front->issue << endl;
            cout << "Enter your priority - urgent/routine! " <<front->priority << endl;
            cout << endl;
        }
    }

    void RequeueStudent()
    {
        if (IsEmpty())
        {
            cout << "Queue is Empty!" << endl;
        }
        else
        {
            Node* temp = front;

            if (front == rear)
            {
                front = NULL;
                rear = NULL;
            }
            else
            
            {
                if (front->counter > 2)
                {
                    cout << "Limit Escalated! The Student cannot be requeued :( " << endl;
                }
                else
               

                front = front->next;
                rear = temp;
                front->counter++;

                cout << " Student Requeued! " << endl;


               
            }
        }



    }

    void Display()
    {
        if (IsEmpty())
        {
            cout << "Queue is Empty!" << endl;
        }
        else
        {
            Node* temp = front;

            cout << " ";

            do
            {
                cout << "Student ID: " << temp->name << endl;
                cout << "Student Name: " << temp->ID << endl;
                cout << "Student's Issue: " << temp->issue << endl;
                cout << "Student's Issue Priority: " << temp->priority << endl;
                cout << endl;
                temp = temp->next;

            } while (temp != front);

            cout << endl;
        }
    }


};

int main()
{
    CircularLinkedQueue q;

    int choice;
    int ID;
    string name, issue, priority;

    do
    {
        cout << endl;
        cout << "1. Add Student. " << endl;
        cout << "2. Serve Student. " << endl;
        cout << "3. Peek Next. " << endl;
        cout << "4. Display Queue. " << endl;
        cout << "5. Requeue Student. " << endl;
        cout << "6. Exit" << endl;

        cout << "Enter choice: ";
        cin >> choice;

        switch (choice)
        {
        case 1:
            cout << "Enter Student ID: ";
            cin >> ID;
            cout << "Enter Student Name: ";
            cin >> name;
            cout << "Write your Issue: ";
            cin >> issue;
            cout << "Write your Priority: ";
            cin >> priority;


            q.AddStudent(ID, name, issue, priority);
            break;

        case 2:
            q.ServeStudent();
            
            break;

        case 3:
            q.PeekNext();
            break;

        case 4:
            q.Display();
            break;
        case 5:
            q.RequeueStudent();
            break;

        case 6:
            cout << "Program ended." << endl;
            break;

        default:
            cout << "Invalid choice!" << endl;
        }

    } while (choice != 6);

    return 0;
}