#include <iostream> 
using namespace std;



struct Node
{
    int data;
    string d2;
    string d3;
    string d4;
    Node* next;
};

Node* pushnode;
Node* popnode;

class PendingTicketList
{
private:
    Node* head;
    Node* current;
    int length;

public:

    // Constructor 
    PendingTicketList()
    {
        head = NULL;
        current = NULL;
        length = 0;
    }

    // Insert ticket in sorted order 
    void InsertTicket(int id, string n, string i, string p)
    {
        if (!IsFull())
        {

            Node* newNode = new Node;

            newNode->data = id;
            newNode->d2 = n;
            newNode->d3 = i;
            newNode->d4 = p;
            newNode->next = NULL;

            Node* previous = NULL;
            Node* currentNode = head;

            // Find correct position 
            while (currentNode != NULL && currentNode->data < id)
            {
                previous = currentNode;
                currentNode = currentNode->next;
            }

            // Insert at beginning 
            if (previous == NULL)
            {
                newNode->next = head;
                head = newNode;
            }
            // Insert in middle or end 
            else
            {
                newNode->next = currentNode;
                previous->next = newNode;
            }

            length++;

            cout << "The ticket has been inserted! " << endl;
        }
    }

    // Search ticket 
    bool RetrieveTicket(int id)
    {
        if (!IsEmpty())
        {
            Node* temp = head;

            while (temp != NULL && temp->data <= id)
            {
                if (temp->data == id)
                    return true;

                temp = temp->next;
                cout << "The ticket has been retrieved! " << endl;
            }

            return false;
        }

        return false;
    }

    // Delete Ticket 
    Node* DeleteTicket(int id)
    {
        if (!IsEmpty())

        {
            Node* previous = NULL;
            Node* temp = head;

            // Find Ticket 
            while (temp != NULL && temp->data != id)
            {
                previous = temp;
                temp = temp->next;
            }

            // Ticket not found 
            if (temp == NULL)
            {
                cout << "Ticket not found." << endl;
                return NULL;
            }

            // Delete first node 
            if (previous == NULL)
            {
                head = head->next;
            }
            // Delete middle or last node 
            else
            {
                previous->next = temp->next;
            }

            temp->next = NULL;
            length--;

            return temp;
        }

        return NULL;
    }

    // Check if list is empty 
    bool IsEmpty()
    {
        return (head == NULL);
    }

    // Check if list is full 
    bool IsFull()
    {
        Node* temp;

        try
        {
            temp = new Node;
            delete temp;
            return false;
        }
        catch (...)
        {
            return true;
        }
    }

    // Return length 
    int LengthIs()
    {
        return length;
    }


    // Display list 
    void Display()
    {
        Node* temp = head;

        cout << "List: ";

        while (temp != NULL)
        {
            cout << temp->data << " ";
            temp = temp->next;
        }

        cout << endl;
    }
};

class ResolvedTicketsStack
{
    Node* top;

public:

    ResolvedTicketsStack()
    {
        top = NULL;
    }

    bool IsEmpty()
    {
        return top == NULL;
    }

    void Push(Node* newNode)
    {
        newNode->next = top;
        top = newNode;
    }

    Node* Pop()
    {
        if (IsEmpty())
        {
            cout << "Stack is Empty" << endl;
            return NULL;
        }
        else
        {
            Node* temp = top;

            cout << "Deleted: " << temp->data << endl;

            top = top->next;
            temp->next = NULL;

            return temp;
        }
    }

    void Peek()
    {
        if (IsEmpty())
        {
            cout << "Stack is Empty" << endl;
        }
        else
        {
            cout << "Top item: " << top->data << endl;
        }
    }

    void Display()
    {
        if (IsEmpty())
        {
            cout << "Stack is Empty" << endl;
        }
        else
        {
            Node* temp = top;

            while (temp != NULL)
            {
                cout << temp->data << endl;
                temp = temp->next;
            }
        }
    }
};


int main()
{
    PendingTicketList list;
    ResolvedTicketsStack stack;

    int choice;
    int id;

    string n, i, p;

    do
    {
        cout << "\n===== TICKETS LIST =====" << endl;
        cout << "1. Add a new Ticket. " << endl;
        cout << "2. Search Ticket. " << endl;
        cout << "3. Cancel/Delete Ticket. " << endl;
        cout << "4. Display Pending tickets. " << endl;
        cout << "5. Resolve Ticket " << endl; //add to stack 
        cout << "6. Undo Last Resolution. " << endl; //remove from stack 
        cout << "7. View last Resolved Ticket " << endl; //pop/view 
        cout << "8. Display Resolved Tickets. " << endl;


        cout << "Enter your choice: ";
        cin >> choice;

        switch (choice)
        {
        case 1:
            cout << "Enter Ticket ID: ";
            cin >> id;

            cout << "Enter Student Name: ";
            cin >> n;

            cout << "Write your issue: ";
            cin >> i;

            cout << "Enter Issue Priority: ";
            cin >> p;

            list.InsertTicket(id, n, i, p);
            cout << "Ticket Added! " << endl;
            break;

        case 2:
            cout << "Enter ticket ID to search: ";
            cin >> id;

            if (list.RetrieveTicket(id))
                cout << "Ticket found." << endl;
            else
                cout << "Ticket not found." << endl;

            break;

        case 3:
            cout << "Enter Ticket ID to delete: ";
            cin >> id;

            delete list.DeleteTicket(id);
            cout << "Ticket cancelled." << endl;
            break;

        case 4:
            list.Display();
            break;

        case 5:
            cout << "Enter Ticket ID to resolve: ";
            cin >> id;

            pushnode = list.DeleteTicket(id);

            if (pushnode != NULL)
            {
                stack.Push(pushnode);
                cout << "Ticket resolved and moved to stack." << endl;
            }
            break;

        case 6:
            popnode = stack.Pop();

            if (popnode != NULL)
            {
                list.InsertTicket(popnode->data, popnode->d2, popnode->d3, popnode->d4);
                delete popnode;
                cout << "Ticket returned to pending list." << endl;
            }
            break;

        case 7:
            stack.Peek();
            break;

        case 8:
            stack.Display();
            break;


        case 0:
            cout << "Program ended." << endl;
            break;

        default:
            cout << "Invalid choice." << endl;
        }

    } while (choice != 0);

    return 0;
}