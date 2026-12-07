#include <iostream>
#include <iomanip>
#include <fstream>
using namespace std;

int flightduration(int dhrs, int dmins, int ahrs, int amins)
{
    int departure = dhrs * 60 + dmins;
    int arrival = ahrs * 60 + amins;

    if (arrival < departure)
        arrival += 1440;

    return arrival - departure;
}

struct Flight
{
    int flightID;
    string src;
    string dest;
    string airline;
    string flightType;

    int depHours;
    int depMins;
    int arrHours;
    int arrMins;
    int ETAHours;
    int ETAMins;

    int flightdur;
    int price;
    int delaymins;
    string status;
    int priority;
    bool inQ;

    Flight()
    {
        flightID = 0;
        src = " ";
        dest = " ";
        airline = " ";
        depHours = 0;
        depMins = 0;
        arrHours = 0;
        arrMins = 0;
        flightdur = 0;
        price = 0;
        delaymins = 0;
        status = "Not departed yet. ";
        priority = 100;
        inQ = false;
    }

    Flight(int ID, string sr, string ds, string aline, int dhrs, int dmins, int ahrs, int amins, int pri,
        string type, bool Q)
    {
        flightID = ID;
        src = sr;
        dest = ds;
        airline = aline;
        flightType = type;
        depHours = dhrs;
        depMins = dmins;
        price = pri;

        flightdur = flightduration(dhrs, dmins, ahrs, amins);

        int expectedArrival = dhrs * 60 + dmins + flightdur;
        ETAHours = (expectedArrival / 60) % 24;
        ETAMins = expectedArrival % 60;

        arrHours = ETAHours;
        arrMins = ETAMins;
        status = "On-time";
        delaymins = 0;
        priority = priorityscore();
        inQ = Q;
    }
    int flightduration(int dhrs, int dmins, int ahrs, int amins)
    {
        int departure = dhrs * 60 + dmins;
        int arrival = ahrs * 60 + amins;

        if (arrival < departure)
            arrival += 1440;

        return arrival - departure;
    }
    int priorityscore()
    {
        int basescore;
        if (status == "Emergency")
            basescore = 300;
        else if (status == "Delayed")
            basescore = 200;
        else
            basescore = 100;

        return basescore + delaymins;

    }
};

struct Node
{
    Flight data;
    Node* left;
    Node* right;
    Node* p;
    Node(int ID, string sr, string ds, string aline, int dh, int dm, int ah, int am, int pri, string type, bool Q) : data(ID, sr, ds,
        aline, dh, dm, ah, am, pri, type, Q)
    {
        left = nullptr;
        right = nullptr;
        p = nullptr;
    }
};

class BST
{
public:
    Node* root;

    BST()
    {
        root = nullptr;
    }

    Node* search(int flightID)
    {
        Node* x = root;

        while (x != nullptr && x->data.flightID != flightID)
        {
            if (flightID < x->data.flightID)
                x = x->left;
            else
                x = x->right;
        }

        return x;
    }

    void insert(int ID, string sr, string ds, string aline, int dh, int dm, int ah, int am, int pri, string type, bool inQ)
    {
        if (search(ID) != nullptr)
        {
            cout << "\n A flight with this ID is already in the database.try another ID." << endl;
            return;
        }

        Node* z = new Node(ID, sr, ds, aline, dh, dm, ah, am, pri, type, false);
        Node* y = nullptr;
        Node* x = root;

        while (x != nullptr)
        {
            y = x;

            if (z->data.flightID < x->data.flightID)
                x = x->left;
            else
                x = x->right;
        }

        z->p = y;

        if (y == nullptr)
            root = z;
        else if (z->data.flightID < y->data.flightID)
            y->left = z;
        else
            y->right = z;
    }

    Node* minimum(Node* x)
    {
        while (x->left != nullptr)
            x = x->left;

        return x;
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

    void deletekey(int flightID)
    {
        Node* z = search(flightID);

        if (z == nullptr)
        {
            cout << "Flight not found. :(" << endl;
            return;
        }

        if (z->left == nullptr)
            transplant(z, z->right);
        else if (z->right == nullptr)
            transplant(z, z->left);
        else
        {
            Node* y = minimum(z->right);

            if (y->p != z)
            {
                transplant(y, y->right);
                y->right = z->right;
                y->right->p = y;
            }

            transplant(z, y);
            y->left = z->left;
            y->left->p = y;
        }

        delete z;
        cout << "Flight removed from the database" << endl;
    }

    void updateFlight(int flightID)
    {
        Node* temp = search(flightID);

        if (temp == nullptr)
        {
            cout << "Flight not found :(" << endl;
            return;
        }

        int choice;
        cout << "\nUPDATE FLIGHT" << endl;
        cout << "1. Cancel Flight" << endl;
        cout << "2. Delay Flight" << endl;
        cout << "3. Early Departure" << endl;
        cout << "Enter your choice: ";
        cin >> choice;

        if (choice == 1)
        {
            deletekey(flightID);
            return;
        }
        else if (choice == 2 || choice == 3)
        {
            if (temp->data.status == "Cancelled")
            {
                cout << "The flight is cancelled " << endl;
                return;
            }

            int delaymins;
            char colon;
            cout << "Enter change in time (mins): ";
            cin >> delaymins;
            int departure = temp->data.depHours * 60 + temp->data.depMins;

            if (choice == 2)
            {
                departure += delaymins;
                temp->data.status = "Delayed";
                temp->data.delaymins = delaymins;
            }
            else
            {
                departure -= delaymins;
                temp->data.status = "Early";
                temp->data.delaymins = 0;
            }

            departure = (departure % 1440 + 1440) % 1440;
            int arrival = (departure + temp->data.flightdur) % 1440;

            temp->data.depHours = departure / 60;
            temp->data.depMins = departure % 60;
            temp->data.arrHours = arrival / 60;
            temp->data.arrMins = arrival % 60;
            temp->data.ETAHours = temp->data.arrHours;
            temp->data.ETAMins = temp->data.arrMins;

            cout << "Flight updated ." << endl;
            cout << "updated departure time: " << setfill('0') << setw(2) << temp->data.depHours << ":" << setw(2) << temp->data.depMins << endl;
            cout << "Updated arrival time: " << setw(2) << temp->data.arrHours << ":" << setw(2) << temp->data.arrMins << endl;
            cout << "Flight status: " << temp->data.status << endl;
            if (temp->data.status == "Delayed")
                cout << "Departure delay: " << temp->data.delaymins << " minutes" << endl;
        }
        else
        {
            cout << "Invalid choice! :(" << endl;
        }
    }

    void flightdurETA(int flightID)
    {
        Node* z = search(flightID);

        if (z == nullptr)
        {
            cout << "\nFlight not found :( " << endl;
            return;
        }

        if (z->data.status == "Cancelled")
        {
            cout << "\nFlight Status: Cancelled" << endl;
            cout << "ETA cannot be calculated for a cancelled flight" << endl;
            return;
        }

        cout << "\n FLIGHT ETA DETAILS" << endl;
        cout << "Flight ID: " << z->data.flightID << endl;
        cout << "Departure Time: " << setfill('0') << setw(2) << z->data.depHours << ":" << setw(2) << z->data.depMins << endl;
        cout << "ETA: " << setw(2) << z->data.ETAHours << ":" << setw(2) << z->data.ETAMins << endl;
        cout << "Flight Duration: " << z->data.flightdur / 60 << "h " << z->data.flightdur % 60 << "m" << endl;
        cout << "Updated Arrival Time: " << setw(2) << z->data.arrHours << ":" << setw(2) << z->data.arrMins << endl;
        cout << "Flight Status: " << z->data.status << endl;

        if (z->data.status == "Delayed")
            cout << "Departure Delay: " << z->data.delaymins << " minutes" << endl;

    }

    void analysis(Node* x, int& domTotal, int& domOnTime, int& domEarly, int& domDelayed, int& domDelayTotal, int& domDelayedCount,
        int& intTotal, int& intOnTime, int& intEarly, int& intDelayed, int& intDelayTotal, int& intDelayedCount)
    {
        if (x == nullptr)
            return;
        if (x->data.status == "On-Time" || x->data.status == "Early" || x->data.status == "Delayed")
        {
            if (x->data.flightType == "Domestic")
            {
                domTotal++;

                if (x->data.status == "On-Time")
                    domOnTime++;
                else if (x->data.status == "Early")
                    domEarly++;
                else if (x->data.status == "Delayed")
                {
                    domDelayed++;
                    domDelayTotal += x->data.delaymins;
                    domDelayedCount++;
                }
            }
            else if (x->data.flightType == "International")
            {
                intTotal++;

                if (x->data.status == "On-Time")
                    intOnTime++;
                else if (x->data.status == "Early")
                    intEarly++;
                else if (x->data.status == "Delayed")
                {
                    intDelayed++;
                    intDelayTotal += x->data.delaymins;
                    intDelayedCount++;
                }
            }
        }

        analysis(x->left, domTotal, domOnTime, domEarly, domDelayed, domDelayTotal, domDelayedCount, intTotal, intOnTime, intEarly, intDelayed,
            intDelayTotal, intDelayedCount);

        analysis(x->right, domTotal, domOnTime, domEarly, domDelayed, domDelayTotal, domDelayedCount, intTotal, intOnTime, intEarly, intDelayed,
            intDelayTotal, intDelayedCount);
    }

    void flightPerformance()
    {
        int domTotal = 0, domOnTime = 0, domEarly = 0, domDelayed = 0;
        int domDelayTotal = 0, domDelayedCount = 0;

        int intTotal = 0, intOnTime = 0, intEarly = 0, intDelayed = 0;
        int intDelayTotal = 0, intDelayedCount = 0;

        analysis(root, domTotal, domOnTime, domEarly, domDelayed, domDelayTotal, domDelayedCount, intTotal, intOnTime, intEarly, intDelayed,
            intDelayTotal, intDelayedCount);

        cout << "\nFLIGHT PERFORMANCE ANALYSIS" << endl;

        cout << "\n------- DOMESTIC FLIGHTS -----" << endl;

        if (domTotal == 0)
            cout << "No domestic flights available." << endl;
        else
        {
            cout << "Total Completed Flights: " << domTotal << endl;
            cout << fixed << setprecision(2);
            cout << "On-Time: " << (domOnTime * 100) / domTotal << "%" << endl;
            cout << "Early: " << (domEarly * 100) / domTotal << "%" << endl;
            cout << "Delayed: " << (domDelayed * 100) / domTotal << "%" << endl;

            if (domDelayedCount > 0)
                cout << "Average Delay: " << domDelayTotal / domDelayedCount << " minutes" << endl;
            else
                cout << "Average Delay: 0 minutes" << endl;
        }

        cout << "\n----- INTERNATIONAL FLIGHTS ----" << endl;

        if (intTotal == 0)
            cout << "No international flights available." << endl;
        else
        {
            cout << "Total Completed Flights: " << intTotal << endl;
            cout << fixed << setprecision(2);
            cout << "On-Time: " << (intOnTime * 100) / intTotal << "%" << endl;
            cout << "Early: " << (intEarly * 100) / intTotal << "%" << endl;
            cout << "Delayed: " << (intDelayed * 100) / intTotal << "%" << endl;

            if (intDelayedCount > 0)
                cout << "Average Delay: " << intDelayTotal / intDelayedCount << " minutes" << endl;
            else

                cout << "Average Delay: 0 minutes" << endl;
        }
        cout << "\n DOMESTIC vs INTERNATIONAL" << endl;

        if (domDelayedCount > 0 && intDelayedCount > 0)
        {
            float domAverage = domDelayTotal / domDelayedCount;
            float intAverage = intDelayTotal / intDelayedCount;

            if (domAverage > intAverage)
                cout << "Domestic flights have good performance. " << endl;
            else if (intAverage > domAverage)
                cout << "International flights have good performane." << endl;
            else
                cout << "Both have the same performance ." << endl;
        }

    }

    void inorder(Node* x)
    {
        if (x != nullptr)
        {
            inorder(x->left);

            cout << "\nFlight ID: " << x->data.flightID << " ";

            inorder(x->right);
        }
    }

    void display()
    {
        cout << "display of all flights (ascending by ID):\n";
        inorder(root);

    }
};

class Graph
{
    struct Edge
    {
        int dest;
        int flightID;
        Edge* next;
    };

    static const int MAX_AIRPORTS = 100;
    string airports[MAX_AIRPORTS];
    Edge* adj[MAX_AIRPORTS];
    int airportCount;

    int findAirport(string name)
    {
        for (int i = 0; i < airportCount; i++)
            if (airports[i] == name)
                return i;
        return -1;
    }

    int addAirport(string name)
    {
        int index = findAirport(name);
        if (index != -1)
            return index;
        if (airportCount >= MAX_AIRPORTS)
            return -1;
        airports[airportCount] = name;
        adj[airportCount] = nullptr;
        airportCount++;
        return airportCount - 1;
    }

    void insertEdge(int source, int destination, int flightID)
    {
        Edge* temp = adj[source];
        while (temp != nullptr)
        {
            if (temp->flightID == flightID)
                return;
            temp = temp->next;
        }

        Edge* newEdge = new Edge;
        newEdge->dest = destination;
        newEdge->flightID = flightID;
        newEdge->next = nullptr;

        if (adj[source] == nullptr || adj[source]->flightID > flightID)
        {
            newEdge->next = adj[source];
            adj[source] = newEdge;
        }
        else
        {
            Edge* current = adj[source];
            while (current->next != nullptr && current->next->flightID < flightID)
                current = current->next;
            newEdge->next = current->next;
            current->next = newEdge;
        }
    }

    void printRoute(int pathAirports[], int pathFlights[], int legs, int fare)
    {
        for (int i = 0; i < legs; i++)
            cout << airports[pathAirports[i]] << " -- Flight ID: " << pathFlights[i] << " --> ";
        cout << airports[pathAirports[legs]] << endl;
        cout << "Number of legs: " << legs << endl;
        cout << "Total fare: PKR " << fare << endl;
    }

    void DFS(int current, int destination, int legs, bool visited[], int pathAirports[], int pathFlights[],
        int fare, BST& tree, int& routeCount, int& lowestFare, int bestAirports[], int bestFlights[], int& bestLegs)
    {
        if (current == destination)
        {
            routeCount++;
            cout << "\nRoute " << routeCount << ":" << endl;
            printRoute(pathAirports, pathFlights, legs, fare);

            if (fare < lowestFare)
            {
                lowestFare = fare;
                bestLegs = legs;
                for (int i = 0; i <= legs; i++)
                    bestAirports[i] = pathAirports[i];
                for (int i = 0; i < legs; i++)
                    bestFlights[i] = pathFlights[i];
            }
            return;
        }
        if (legs == 4)
            return;

        Edge* currentEdge = adj[current];
        while (currentEdge != nullptr)
        {
            int next = currentEdge->dest;
            if (visited[next] == false)
            {
                Node* flight = tree.search(currentEdge->flightID);
                if (flight != nullptr)
                {
                    visited[next] = true;
                    pathAirports[legs + 1] = next;
                    pathFlights[legs] = currentEdge->flightID;
                    DFS(next, destination, legs + 1, visited, pathAirports, pathFlights,
                        fare + flight->data.price, tree, routeCount, lowestFare, bestAirports, bestFlights, bestLegs);
                    visited[next] = false;
                }
            }
            currentEdge = currentEdge->next;
        }
    }

public:
    Graph()
    {
        airportCount = 0;
        for (int i = 0; i < MAX_AIRPORTS; i++)
            adj[i] = nullptr;
    }

    ~Graph()
    {
        clearGraph();
    }

    void clearGraph()
    {
        for (int i = 0; i < airportCount; i++)
        {
            Edge* current = adj[i];
            while (current != nullptr)
            {
                Edge* temp = current;
                current = current->next;
                delete temp;
            }
            adj[i] = nullptr;
        }
        airportCount = 0;
    }

    void addFlight(Flight f)
    {
        int source = addAirport(f.src);
        int destination = addAirport(f.dest);
        if (source == -1 || destination == -1)
        {
            cout << "Maximum airport limit reached." << endl;
            return;
        }
        insertEdge(source, destination, f.flightID);
    }

    void removeFlight(int flightID)
    {
        for (int i = 0; i < airportCount; i++)
        {
            Edge* current = adj[i];
            Edge* previous = nullptr;
            while (current != nullptr)
            {
                if (current->flightID == flightID)
                {
                    if (previous == nullptr)
                        adj[i] = current->next;
                    else
                        previous->next = current->next;
                    delete current;
                    return;
                }
                previous = current;
                current = current->next;
            }
        }
    }

    void buildGraph(BST& tree, Flight A[], int heapSize)
    {
        clearGraph();
        for (int i = 1; i <= heapSize; i++)
        {
            Node* found = tree.search(A[i].flightID);
            if (found == nullptr)
            {
                cout << "Skipping heap Flight ID " << A[i].flightID << " because it does not exist in BST." << endl;
                continue;
            }
            addFlight(found->data);
        }
    }

    void displayNetwork()
    {
        if (airportCount == 0)
        {
            cout << "No airports available in the network." << endl;
            return;
        }
        cout << "\nAIRPORT NETWORK" << endl;
        for (int i = 0; i < airportCount; i++)
        {
            cout << "\n" << airports[i] << ": ";
            if (adj[i] == nullptr)
                cout << "No outgoing flights";
            Edge* current = adj[i];
            while (current != nullptr)
            {
                cout << "Flight ID: " << current->flightID << " -> " << airports[current->dest] << "   ";
                current = current->next;
            }
        }
        cout << endl;
    }

    void reachableAirports(string source)
    {
        int start = findAirport(source);
        if (start == -1)
        {
            cout << "Airport not found in the network." << endl;
            return;
        }
        bool visited[MAX_AIRPORTS] = { false };
        int Q[MAX_AIRPORTS];
        int front = 0, rear = 0;
        visited[start] = true;
        Q[rear++] = start;
        cout << "Airports reachable from " << source << ": ";
        bool found = false;
        while (front < rear)
        {
            int current = Q[front++];
            Edge* edge = adj[current];
            while (edge != nullptr)
            {
                int next = edge->dest;
                if (visited[next] == false)
                {
                    visited[next] = true;
                    Q[rear++] = next;
                    cout << airports[next] << "  ";
                    found = true;
                }
                edge = edge->next;
            }
        }
        if (found == false)
            cout << "No reachable airports.";
        cout << endl;
    }

    void fewestLegRoute(string source, string destination, BST& tree)
    {
        int start = findAirport(source);
        int finish = findAirport(destination);
        if (start == -1 || finish == -1)
        {
            cout << "Airport not found in the network." << endl;
            return;
        }
        int parent[MAX_AIRPORTS];
        int d[MAX_AIRPORTS];
        int parentFlight[MAX_AIRPORTS];
        bool visited[MAX_AIRPORTS] = { false };
        int Q[MAX_AIRPORTS];
        for (int i = 0; i < airportCount; i++)
        {
            parent[i] = -1;
            d[i] = -1;
            parentFlight[i] = -1;
        }
        int front = 0, rear = 0;
        d[start] = 0;
        visited[start] = true;
        Q[rear++] = start;
        while (front < rear)
        {
            int current = Q[front++];
            Edge* edge = adj[current];
            while (edge != nullptr)
            {
                int next = edge->dest;
                if (visited[next] == false)
                {
                    visited[next] = true;
                    d[next] = d[current] + 1;
                    parent[next] = current;
                    parentFlight[next] = edge->flightID;
                    Q[rear++] = next;
                }
                edge = edge->next;
            }
        }
        if (d[finish] == -1)
        {
            cout << "No route exists from " << source << " to " << destination << "." << endl;
            return;
        }

        int routeAirports[MAX_AIRPORTS];
        int routeFlights[MAX_AIRPORTS];
        int count = 0;
        int current = finish;
        while (current != start)
        {
            routeAirports[count] = current;
            routeFlights[count] = parentFlight[current];
            count++;
            current = parent[current];
        }
        routeAirports[count] = start;

        int totalFare = 0;
        cout << "\nFEWEST-LEG ROUTE" << endl;
        for (int i = count - 1; i >= 0; i--)
        {
            cout << airports[routeAirports[i + 1]] << " -- Flight ID: " << routeFlights[i] << " --> ";
            Node* flight = tree.search(routeFlights[i]);
            if (flight != nullptr)
                totalFare += flight->data.price;
        }
        cout << airports[routeAirports[0]] << endl;
        cout << "Number of legs: " << d[finish] << endl;
        cout << "Total fare: PKR " << totalFare << endl;
    }

    void allRoutes(string source, string destination, BST& tree)
    {
        int start = findAirport(source);
        int finish = findAirport(destination);
        if (start == -1 || finish == -1)
        {
            cout << "Airport not found in the network." << endl;
            return;
        }
        bool visited[MAX_AIRPORTS] = { false };
        int pathAirports[5];
        int pathFlights[4];
        int bestAirports[5];
        int bestFlights[4];
        int routeCount = 0;
        int lowestFare = 2147483647;
        int bestLegs = 0;
        visited[start] = true;
        pathAirports[0] = start;
        cout << "\nALL AVAILABLE ROUTES" << endl;
        DFS(start, finish, 0, visited, pathAirports, pathFlights, 0, tree,
            routeCount, lowestFare, bestAirports, bestFlights, bestLegs);
        if (routeCount == 0)
        {
            cout << "No route exists from " << source << " to " << destination << "." << endl;
            return;
        }
        cout << "\nLOWEST-FARE ROUTE" << endl;
        printRoute(bestAirports, bestFlights, bestLegs, lowestFare);
        cout << "Lowest fare route marked." << endl;
    }
};


bool higherPriority(Flight A, Flight B)
{
    if (A.priority > B.priority)
        return true;

    if (A.priority == B.priority)
    {
        int timeA = A.depHours * 60 + A.depMins;
        int timeB = B.depHours * 60 + B.depMins;

        if (timeA < timeB)
            return true;

        if (timeA == timeB && A.flightID < B.flightID)
            return true;
    }

    return false;
}
void Heapify(Flight A[], int i, int heapSize)
{
    int left = 2 * i;
    int right = 2 * i + 1;
    int largest = i;

    if (left <= heapSize && higherPriority(A[left], A[largest]))
    {
        largest = left;
    }

    if (right <= heapSize && higherPriority(A[right], A[largest]))
    {
        largest = right;
    }

    if (largest != i)
    {
        Flight temp = A[i];
        A[i] = A[largest];
        A[largest] = temp;

        Heapify(A, largest, heapSize);
    }
}


void BuildHeap(Flight A[], int n, int& heapSize)
{
    heapSize = n;

    for (int i = n / 2; i >= 1; i--)
    {
        Heapify(A, i, heapSize);
    }

}

void HeapSort(Flight A[], int n)
{
    int heapSize;
    BuildHeap(A, n, heapSize);

    for (int i = n; i >= 2; i--)
    {
        Flight temp = A[1];
        A[1] = A[i];
        A[i] = temp;

        heapSize--;

        Heapify(A, 1, heapSize);
    }
}

Flight ExtractMax(Flight A[], int& heapSize)
{
    if (heapSize < 1)
        return Flight();

    Flight max = A[1];

    A[1] = A[heapSize];

    heapSize--;

    if (heapSize >= 1)
        Heapify(A, 1, heapSize);

    return max;
}


void UpdatePriority(Flight A[], int i, int key, int heapSize)
{
    int p = A[i].priority;
    A[i].priority = key;

    if (key > p)
        while (i > 1 && higherPriority(A[i], A[i / 2]))
        {
            Flight temp = A[i];
            A[i] = A[i / 2];
            A[i / 2] = temp;

            i = i / 2;
        }
    if (key < p)

        Heapify(A, i, heapSize);
}

void HeapifyUp(Flight A[], int i)
{
    while (i > 1 && higherPriority(A[i], A[i / 2]))
    {
        Flight temp = A[i];
        A[i] = A[i / 2];
        A[i / 2] = temp;

        i = i / 2;
    }
}

void InsertKey(Flight A[], Flight key, int& heapSize)
{
    if (heapSize >= 99)
    {
        cout << "Heap is full ." << endl;
        return;
    }

    heapSize++;

    A[heapSize] = key;

    HeapifyUp(A, heapSize);  //if we have to cmp a child with its p then heapify up (insert at the end
    // of the heap) but if a parent with its children then heapify down (removing a root or p)
}

int SearchHeap(Flight A[], int key, int heapSize)
{
    for (int i = 1; i <= heapSize; i++)
    {
        if (A[i].flightID == key)
        {
            return i;
        }
    }
    return -1;

}
void RegisterFlight(Flight A[], int& heapSize, BST& tree, Graph& graph)
{
    int id;
    int choice;
    int delaymins = 0;

    cout << "Enter flight ID to register: ";
    cin >> id;

    Node* found = tree.search(id);

    if (found == nullptr)
    {
        cout << "A record with this id does not exist in database:( " << endl;
        return;
    }

    if (SearchHeap(A, id, heapSize) != -1)
    {
        cout << "Duplicate ID cannot exist" << endl;
        return;
    }
    if (heapSize >= 99)
    {
        cout << "Heap is full ." << endl;
        return;
    }
    if (found->data.inQ == true)
    {
        cout << "Flight is already waiting in departure queue ." << endl;
        return;
    }
    cout << "\nEnter your flight status:" << endl;
    cout << "1. On-time" << endl;
    cout << "2. Delayed" << endl;
    cout << "3. Emergency" << endl;
    cout << "Enter your choice: ";
    cin >> choice;

    if (choice == 1)
    {
        found->data.status = "On-time";
        found->data.delaymins = 0;
    }
    else if (choice == 2)
    {
        cout << "Enter delay minutes: ";
        cin >> delaymins;
        if (delaymins < 1 || delaymins > 99)
        {
            cout << "Invalid delay minutes :(" << endl;
            return;
        }

        found->data.delaymins += delaymins;
        found->data.status = "Delayed";

        int departure = found->data.depHours * 60 + found->data.depMins + delaymins; //this
        int arrival = departure + found->data.flightdur;

        found->data.depHours = (departure / 60) % 24;
        found->data.depMins = departure % 60;
        found->data.arrHours = (arrival / 60) % 24;
        found->data.arrMins = arrival % 60;
        found->data.ETAHours = found->data.arrHours;
        found->data.ETAMins = found->data.arrMins;
    }
    else if (choice == 3)
    {
        found->data.status = "Emergency";
    }
    else
    {
        cout << "Invalid choice :(" << endl;
        return;
    }
    found->data.priority = found->data.priorityscore();

    Flight f = found->data;
    f.inQ = true;

    InsertKey(A, f, heapSize);
    found->data.inQ = true;
    graph.addFlight(found->data);
    cout << "Flight enqueued ." << endl;
}

void AddFlightRecord(BST& tree)
{
    int ID, dh, dm, ah, am, pri, choice, delaymins;
    string sr, ds, aline, type, s;
    char colon;
    bool inQ;

    cout << "Enter Flight ID: ";
    cin >> ID;

    if (tree.search(ID) != nullptr)
    {
        cout << "A flight with this IDalready exists" << endl;
        return;
    }

    cout << "Enter source: ";
    cin >> sr;
    cout << "Enter destination: ";
    cin >> ds;
    cout << "Enter airline: ";
    cin >> aline;
    cout << "Enter flight type (Domestic/International): ";
    cin >> type;
    cout << "Enter departure time (HH:MM): ";
    cin >> dh >> colon >> dm;
    cout << "Enter arrival time (HH:MM): ";
    cin >> ah >> colon >> am;
    cout << "Enter ticket price: ";
    cin >> pri;

    tree.insert(ID, sr, ds, aline, dh, dm, ah, am, pri, type, false);
    cout << "Flight added to database." << endl;
}

void viewNextFlight(Flight A[], int heapSize)
{
    if (heapSize < 1)
    {
        cout << "No flights availabe :(" << endl;
        return;
    }

    cout << "The next flight ready to take off is: "
        << A[1].flightID << "with priority score: " << A[1].priority << endl;
}

void ClearFlight(Flight A[], int& heapSize, BST& tree, Graph& graph)
{
    if (heapSize < 1)
    {
        cout << "No flights available :( " << endl;
        return;
    }

    Flight cleared = ExtractMax(A, heapSize);
    Node* found = tree.search(cleared.flightID);
    if (found != nullptr)
    {
        found->data.inQ = false;
        found->data.status = "Cleared";
    }
    graph.removeFlight(cleared.flightID);
    cout << "The highest-priority flight has taken-off " << endl;
}

void DeclareEmergency(Flight A[], int heapSize, BST& tree)
{
    int id;
    cout << "Enter Flight ID: ";
    cin >> id;
    int i = SearchHeap(A, id, heapSize);

    if (i == -1)
    {
        cout << "Flight ID not found in departure queue.. " << endl;
        return;
    }

    if (A[i].status != "Emergency")
    {
        A[i].status = "Emergency";
    }
    else
    {
        cout << "The flight is already declared as EMERGENCY!!!!" << endl;
        return;
    }

    int newScore = A[i].priorityscore();
    UpdatePriority(A, i, newScore, heapSize);

    Node* found = tree.search(id);
    if (found != nullptr)
    {
        found->data.status = A[i].status;
        found->data.priority = A[i].priority;
    }
}

void ReportFlightDelay(Flight A[], int heapSize, BST& tree)
{
    int id, delaymins;
    char colon;
    cout << "Enter Flight ID";
    cin >> id;

    int i = SearchHeap(A, id, heapSize);
    if (i == -1)
    {
        cout << "Flight not foundd in the departure queue " << endl;
        return;
    }

    cout << "Enter your DELAY MINUTES: ";
    cin >> delaymins;

    if (delaymins < 0 || delaymins>99)
    {
        cout << "Delay is invalid must be between 0-99" << endl;
        return;
    }

    A[i].delaymins += delaymins;
    A[i].status = "Delayed";

    int departure = A[i].depHours * 60 + A[i].depMins + delaymins;
    int arrival = departure + A[i].flightdur;

    A[i].depHours = (departure / 60) % 24;
    A[i].depMins = departure % 60;
    A[i].arrHours = (arrival / 60) % 24;
    A[i].arrMins = arrival % 60;
    A[i].ETAHours = A[i].arrHours;
    A[i].ETAMins = A[i].arrMins;

    int newScore = A[i].priorityscore();
    UpdatePriority(A, i, newScore, heapSize);

    Node* found = tree.search(id);
    if (found != nullptr)
    {
        found->data = A[i];
    }
}

void updateHeap(Flight A[], int& heapSize, BST& tree)
{
    int i = 1;
    while (i <= heapSize)
    {
        Node* found = tree.search(A[i].flightID);
        if (found == nullptr || found->data.status == "Cancelled" || found->data.status == "Cleared")
        {
            A[i] = A[heapSize];
            heapSize--;
        }
        else
        {
            A[i] = found->data;
            A[i].inQ = true;
            A[i].priority = A[i].priorityscore();
            found->data.inQ = true;
            i++;
        }
    }
    int n = heapSize;
    BuildHeap(A, n, heapSize);
}

void DisplayFlight(Flight A[], int heapSize)
{
    if (heapSize < 1)
    {
        cout << "No flights available! :( " << endl;
        return;
    }

    Flight temp[100];
    for (int i = 1; i <= heapSize; i++)
    {
        temp[i] = A[i];
    }
    int tempSize = heapSize;
    while (tempSize > 0)
    {
        Flight next = ExtractMax(temp, tempSize);

        cout << "\nFlight ID: " << next.flightID << "  " << "\nPriority Score: " << next.priority << "  ";
    }
}

int CountFlights(Node* x)
{
    if (x == nullptr)
        return 0;

    return 1 + CountFlights(x->left) + CountFlights(x->right);
}

void SaveBST(Node* x, ofstream& fout)
{
    if (x == nullptr)
        return;

    SaveBST(x->left, fout);

    fout << x->data.flightID << " " << quoted(x->data.src) << " " << quoted(x->data.dest) << " " << quoted(x->data.airline) << " "
        << quoted(x->data.flightType) << " " << x->data.depHours << " " << x->data.depMins << " " << x->data.arrHours << " "
        << x->data.arrMins << " " << x->data.ETAHours << " " << x->data.ETAMins << " " << x->data.flightdur << " "
        << x->data.price << " " << x->data.delaymins << " " << quoted(x->data.status) << " " << x->data.priority << endl;
    SaveBST(x->right, fout);
}


void SavetoFile(BST& tree, Flight A[], int heapSize)
{
    ofstream fout("flights.txt");
    ofstream qout("priority_flights.txt");

    int total = CountFlights(tree.root);
    fout << total << endl;

    SaveBST(tree.root, fout);
    qout << heapSize << endl;
    for (int i = 1; i <= heapSize; i++)
    {
        qout << A[i].flightID << endl;
    }

    fout.close();
    qout.close();
}


void ClearBST(Node* x)
{
    if (x == nullptr)
        return;
    ClearBST(x->left);
    ClearBST(x->right);
    delete x;
}


void LoadfromFile(BST& tree, Flight A[], int& heapSize)
{
    ifstream fin("flights.txt");
    ifstream qin("priority_flights.txt");

    if (!fin || !qin)
    {
        cout << "Flight files not found. Starting with empty records." << endl;
        return;
    }

    int total = 0;
    int queueTotal = 0;
    fin >> total;
    qin >> queueTotal;

    ClearBST(tree.root);

    tree.root = nullptr;

    heapSize = 0;
    for (int i = 0; i < total; i++)
    {
        int ID, dh, dm, ah, am;
        int etah, etam, duration, pri, delay, priority;
        string sr, ds, aline, type, status;

        fin >> ID >> quoted(sr) >> quoted(ds) >> quoted(aline) >> quoted(type) >> dh >> dm >> ah >> am
            >> etah >> etam >> duration >> pri >> delay >> quoted(status) >> priority;

        tree.insert(ID, sr, ds, aline, dh, dm, ah, am, pri, type, false);

        Node* found = tree.search(ID);
        if (found != nullptr)
        {
            found->data.arrHours = ah;
            found->data.arrMins = am;
            found->data.ETAHours = etah;
            found->data.ETAMins = etam;
            found->data.flightdur = duration;
            found->data.delaymins = delay;
            found->data.status = status;
            found->data.priority = priority;
            found->data.inQ = false;
        }
    }

    for (int i = 0; i < queueTotal; i++)
    {
        int id;
        qin >> id;
        Node* found = tree.search(id);
        if (found == nullptr)
            continue;
        if (found->data.status == "Cancelled" || found->data.status == "Cleared")
            continue;
        if (heapSize >= 99 || SearchHeap(A, id, heapSize) != -1)
            continue;

        Flight f = found->data;
        f.priority = f.priorityscore();
        f.inQ = true;
        InsertKey(A, f, heapSize);
        found->data.inQ = true;
    }

    BuildHeap(A, heapSize, heapSize);
    fin.close();
    qin.close();
}


int main()
{
    BST tree;
    Graph graph;

    Flight F[100];
    int heapSize = 0;
    int choice;

    char colon;

    LoadfromFile(tree, F, heapSize);
    graph.buildGraph(tree, F, heapSize);

    do
    {
        cout << "\n FLIGHT MANAGEMENT SYSTEM" << endl;
        cout << " 1. Add flight record " << endl;
        cout << " 2. Display all flights " << endl;
        cout << " 3. Update flight " << endl;
        cout << " 4. Calculate Flight ETA " << endl;
        cout << " 5. Flight Performance Analysis " << endl;
        cout << " 6. Register flight " << endl;
        cout << " 7. View next flight " << endl;
        cout << " 8. Clear flight for takeoff " << endl;
        cout << " 9. Declare emergency " << endl;
        cout << " 10. Report flight delay " << endl;
        cout << " 11. Display Deprrture Board " << endl;
        cout << " 12. Save flights" << endl;
        cout << " 13. Load flights" << endl;
        cout << " 14. Display Airport Network" << endl;
        cout << " 15. Reachable Airports" << endl;
        cout << " 16. Fewest-Leg Route" << endl;
        cout << " 17. All Routes" << endl;
        cout << " 0. Exit" << endl;

        cout << "\n Enter your choice: ";
        cin >> choice;

        int id;

        switch (choice)

        {
        case 1:
            AddFlightRecord(tree);
            break;

        case 2:
            tree.display();
            break;

        case 3:
            cout << "Enter flight id: ";
            cin >> id;
            tree.updateFlight(id);
            updateHeap(F, heapSize, tree);
            graph.buildGraph(tree, F, heapSize);
            break;

        case 4:
            cout << "Enter flight id: ";
            cin >> id;
            tree.flightdurETA(id);
            break;

        case 5:
            tree.flightPerformance();
            break;

        case 6:
            RegisterFlight(F, heapSize, tree, graph);
            break;

        case 7:
            viewNextFlight(F, heapSize);
            break;

        case 8:
            ClearFlight(F, heapSize, tree, graph);
            break;

        case 9:
            DeclareEmergency(F, heapSize, tree);
            break;

        case 10:
            ReportFlightDelay(F, heapSize, tree);
            break;

        case 11:
            DisplayFlight(F, heapSize);
            break;

        case 12:
            SavetoFile(tree, F, heapSize);
            break;

        case 13:
            LoadfromFile(tree, F, heapSize);
            graph.buildGraph(tree, F, heapSize);
            break;

        case 14:
            graph.displayNetwork();
            break;

        case 15:
        {
            string source;
            cout << "Enter source airport: ";
            cin >> source;
            graph.reachableAirports(source);
            break;
        }

        case 16:
        {
            string source, destination;
            cout << "Enter source airport: ";
            cin >> source;
            cout << "Enter destination airport: ";
            cin >> destination;
            graph.fewestLegRoute(source, destination, tree);
            break;
        }

        case 17:
        {
            string source, destination;
            cout << "Enter source airport: ";
            cin >> source;
            cout << "Enter destination airport: ";
            cin >> destination;
            graph.allRoutes(source, destination, tree);
            break;
        }

        case 0:
            break;

        default:
            cout << "Invalid choice :( " << endl;
            break;
        }

    } while (choice != 0);

}