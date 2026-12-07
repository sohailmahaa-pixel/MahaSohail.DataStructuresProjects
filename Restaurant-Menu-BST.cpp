#include<iostream>
#include<string>
using namespace std;

struct Node
{
    int key;
    string name;
    int price;
    Node* left;
    Node* right;
    Node* p;
};

class Menu
{
public:
    Node* root;

    Menu()
    {
        root = nullptr;
    }

    Node* search(int key)
    {
        Node* x = root;

        while (x != nullptr && x->key != key)
        {
            if (key < x->key)
                x = x->left;
            else
                x = x->right;
        }

        return x;
    }

    Node* minimum(Node* x)
    {
        while (x->left != nullptr)
            x = x->left;

        return x;
    }

    void addDish()
    {
        int code, price;
        string name;

        cout << "Enter item code: ";
        cin >> code;

        if (search(code) != nullptr)
        {
            cout << "Item code already exists! :( \n";
            return;
        }

        cout << "Enter dish name: ";
        cin.ignore(1000, '\n');
        getline(cin, name);

        cout << "Enter dish price: Rs. ";
        cin >> price;

        insert(code, name, price);
    }

    void insert(int key, string name, int price)
    {
        Node* z = new Node;
        z->key = key;
        z->name = name;
        z->price = price;
        z->left = nullptr;
        z->right = nullptr;
        z->p = nullptr;

        Node* y = nullptr;
        Node* x = root;

        while (x != nullptr)
        {
            y = x;

            if (z->key < x->key)
                x = x->left;
            else
                x = x->right;
        }

        z->p = y;

        if (y == nullptr)
            root = z;
        else if (z->key < y->key)
            y->left = z;
        else
            y->right = z;

        cout << "Dish added successfully!\n";
    }

    void removeDish()
    {
        int code;

        cout << "Enter item code to remove: ";
        cin >> code;

        deleteNode(code);
    }

    void deleteNode(int key)
    {
        Node* z = search(key);

        if (z == nullptr)
        {
            cout << "Dish not found!\n";
            return;
        }

        if (z->left == nullptr)
        {
            transplant(z, z->right);
        }
        else if (z->right == nullptr)
        {
            transplant(z, z->left);
        }
        else
        {
            Node* y = minimum(z->right);

            if (y->p == z)
            {
                transplant(z, y);

                y->left = z->left;
                y->left->p = y;
            }
            else
            {
                transplant(y, y->right);

                y->right = z->right;
                y->right->p = y;

                transplant(z, y);

                y->left = z->left;
                y->left->p = y;
            }
        }

        delete z;
        cout << "Dish removed successfully!\n";
    }

    void transplant(Node* u, Node* v)
    {
        if (u->p == nullptr)
            root = v;
        else if (u == u->p->left)
            u->p->left = v;
        else
            u->p->right = v;

        if (v != nullptr)
            v->p = u->p;
    }

    void searchDish()
    {
        int code;

        cout << "Enter item code: ";
        cin >> code;

        Node* found = search(code);

        if (found == nullptr)
        {
            cout << "Dish not found!\n";
        }
        else
        {
            cout << "\nDish Found!\n";
            cout << "Item Code: " << found->key << endl;
            cout << "Dish Name: " << found->name << endl;
            cout << "Price: Rs. " << found->price << endl;
        }
    }

    void inorder(Node* x)
    {
        if (x != nullptr)
        {
            inorder(x->left);

            cout << "Item Code: " << x->key << endl;
            cout << " Dish: " << x->name << endl;
            cout << " Price: Rs. " << x->price << endl;

            inorder(x->right);
        }
    }

    void display()
    {
        if (root == nullptr)
        {
            cout << "Menu is empty!\n";
            return;
        }

        cout << "\nFOOD MENU \n";
        inorder(root);
    }
};

class Tray
{
private:
    int arr[3];
    int top;

public:
    Tray()
    {
        top = -1;

        Push(1);
        Push(2);
        Push(3);
    }

    bool IsEmpty()
    {
        return top == -1;
    }

    bool IsFull()
    {
        return top == 2;
    }

    void Push(int item)
    {
        if (IsFull())
        {
            cout << "Tray stack is full!\n";
        }
        else
        {
            top++;
            arr[top] = item;
        }
    }

    int Pop()
    {
        if (IsEmpty())
        {
            cout << "No clean trays available!\n";
            return -1;
        }

        int tray = arr[top];
        top--;

        return tray;
    }

  
    void Display()
    {
        cout << "\nClean trays available: " << top + 1 << endl;

        if (IsEmpty())
        {
            cout << "Tray stack is empty!\n";
        }
        else
        {
            cout << "Trays from top to bottom: ";

            for (int i = top; i >= 0; i--)
                cout << arr[i] << " ";

            cout << endl;
        }
    }

    void Restock()
    {
        if (!IsEmpty())
        {
            cout << "Restocking is permitted only when the tray stack empty!\n";
            cout << "NO RESTOCKING." << endl;
            return;
        }

        Push(1);
        Push(2);
        Push(3);

        cout << "Three clean trays restocked successfully!";
    }
};

struct Order
{
    int orderID;
    string customerName;
    int itemCodes[5];
    string dishNames[5];
    int itemPrices[5];
    int numberOfItems;
    int totalBill;
};

class Kitchen
{
private:
    Order items[5];
    int front;
    int rear;

public:
    Kitchen()
    {
        front = -1;
        rear = -1;
    }

    bool IsEmpty()
    {
        return front == -1;
    }

    bool IsFull()
    {
        return (rear + 1) % 5 == front;
    }

    bool Enqueue(Order item)
    {
        if (IsFull())
        {
            cout << "Kitchen queue is already full! Order rejected. :( \n";
            return false;
        }

        if (front == -1)
        {
            front = 0;
            rear = 0;
        }
        else
        {
            rear = (rear + 1) % 5;
        }

        items[rear] = item;

        cout << "Order placed successfully!\n";
        return true;
    }

    void Dequeue()
    {
        if (IsEmpty())
        {
            cout << "Queue is empty!\n";
            return;
        }

        cout << "Order " << items[front].orderID << " removed from queue.\n";

        if (front == rear)
        {
            front = -1;
            rear = -1;
        }
        else
        {
            front = (front + 1) % 5;
        }
    }

  //  Order Peek()
  //  {
  //      return items[front];
    //}

    void Display()
    {
        if (IsEmpty())
        {
            cout << "No pending orders!\n";
            return;
        }

        int i = front;

        cout << "\nPENDING ORDERS DETAIls\n";

        while (true)
        {
            cout << "\nOrder ID: " << items[i].orderID;
            cout << "\nCustomer: " << items[i].customerName;
            cout << "\nDishes:\n";

            for (int j = 0; j < items[i].numberOfItems; j++)
            {
                cout << items[i].dishNames[j] << endl;
                cout << " Code: " << items[i].itemCodes[j] << endl;
                cout << " Price: Rs. " << items[i].itemPrices[j] << endl;
            }

            cout << "Total Bill: Rs. " << items[i].totalBill << endl;

            if (i == rear)
                break;

            i = (i + 1) % 5;
        }
    }

    void placeOrder(Menu& menu, int& nextOrderID)
    {
        if (IsFull())
        {
            cout << "Kitchen queue is full! Cannot accept new order.\n";
            return;
        }

        Order newOrder;

        newOrder.orderID = nextOrderID;
        newOrder.totalBill = 0;

        cout << "\nTAKING ORDER\n";
        cout << "Order ID: " << newOrder.orderID << endl;

        cout << "Enter customer name: ";
        cin.ignore(1000, '\n');
        getline(cin, newOrder.customerName);

        cout << "Enter number of dishes (1-5): ";
        cin >> newOrder.numberOfItems;

        if (newOrder.numberOfItems < 1 || newOrder.numberOfItems > 5)
        {
            cout << "Invalid number of dishes! Order rejected.\n";
            return;
        }

        for (int i = 0; i < newOrder.numberOfItems; i++)
        {
            cout << "\nEnter item code for dish " << i + 1 << ": ";
            cin >> newOrder.itemCodes[i];

            Node* dish = menu.search(newOrder.itemCodes[i]);

            if (dish == nullptr)
            {
                cout << "Invalid item code! Entire order rejected.\n";
                return;
            }

            newOrder.dishNames[i] = dish->name;
            newOrder.itemPrices[i] = dish->price;

            newOrder.totalBill = newOrder.totalBill + dish->price;
        }

        cout << "\nORDER SUMMARY\n";
        cout << "Order ID: " << newOrder.orderID << endl;
        cout << "Customer: " << newOrder.customerName << endl;

        for (int i = 0; i < newOrder.numberOfItems; i++)
        {
            cout << newOrder.dishNames[i]
                << " | Rs. " << newOrder.itemPrices[i] << endl;
        }

        cout << "Total Bill: Rs. " << newOrder.totalBill << endl;

        if (Enqueue(newOrder))
        {
            nextOrderID++;
        }
    }

    void serveOrder(Tray& cleanTrays)
    {
        if (IsEmpty())
        {
            cout << "No pending orders!\n";
            return;
        }

        if (cleanTrays.IsEmpty())
        {
            cout << "No clean trays available!\n";
            cout << "Order remains in the kitchen queue.\n";
            return;
        }

        Order currentOrder = Peek();

        int tray = cleanTrays.Pop();

        cout << "\nSERVED ORDERS \n";
        cout << "Order ID: " << currentOrder.orderID << endl;
        cout << "Customer: " << currentOrder.customerName << endl;
        cout << "Tray used: " << tray << endl;

        cout << "\nDishes:\n";

        for (int i = 0; i < currentOrder.numberOfItems; i++)
        {
            cout << currentOrder.dishNames[i] << endl;
            cout << " Code: " << currentOrder.itemCodes[i] << endl;
            cout << "price: Rs. " << currentOrder.itemPrices[i] << endl;
        }

        cout << "\nTotal bill IS: Rs. " << currentOrder.totalBill << endl;

        Dequeue();

        cout << "Order served successfully!\n";
        cleanTrays.Display();
    }
};

class FoodCourt
{
private:
    Menu menu;
    Kitchen kitchen;
    Tray cleanTrays;
    int nextOrderID;

public:
    FoodCourt()
    {
        nextOrderID = 1;
    }

    void addDish()
    {
        menu.addDish();
    }

    void removeDish()
    {
        menu.removeDish();
    }

    void searchDish()
    {
        menu.searchDish();
    }

    void displayMenu()
    {
        menu.display();
    }

    void placeOrder()
    {
        kitchen.placeOrder(menu, nextOrderID);
    }

    void displayOrders()
    {
        kitchen.Display();
    }

    void serveOrder()
    {
        kitchen.serveOrder(cleanTrays);
    }

    void displayTrays()
    {
        cleanTrays.Display();
    }

    void restockTrays()
    {
        cleanTrays.Restock();
    }
};

int main()
{
    FoodCourt system;
    int choice;

    do
    {
        cout << "\n CAMPUS FOOD COURT SYSTEM\n";
        cout << "1. Add Dish\n";
        cout << "2. Remove Dish\n";
        cout << "3. Search Dish\n";
        cout << "4. Display Menu\n";
        cout << "5. Place Order\n";
        cout << "6. Serve Next Order\n";
        cout << "7. Restock Clean Trays\n";
        cout << "8. Display Pending Orders\n";
        cout << "9. Display Clean Trays\n";
        cout << "0. Exit\n";
        cout << "Enter choice: ";
        cin >> choice;

        switch (choice)
        {
        case 1:
            system.addDish();
            break;

        case 2:
            system.removeDish();
            break;

        case 3:
            system.searchDish();
            break;

        case 4:
            system.displayMenu();
            break;

        case 5:
            system.placeOrder();
            break;

        case 6:
            system.serveOrder();
            break;

        case 7:
            system.restockTrays();
            break;

        case 8:
            system.displayOrders();
            break;

        case 9:
            system.displayTrays();
            break;

        case 0:
            break;

        default:
            cout << "Invalid choice!\n";
        }

    } while (choice != 0);

    return 0;
}