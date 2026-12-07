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

struct Node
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
    int delayMinutes;
    string status;

    Node* left;
    Node* right;
    Node* p;

    Node(int ID, string sr, string ds, string aline, int dhrs, int dmins, int ahrs, int amins, int pri, string type)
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
        delayMinutes = 0;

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

        while (x != nullptr && x->flightID != flightID)
        {
            if (flightID < x->flightID)
                x = x->left;
            else
                x = x->right;
        }

        return x;
    }

    void insert(int ID, string sr, string ds, string aline, int dh, int dm, int ah, int am, int pri, string type)
    {
        if (search(ID) != nullptr)
        {
            cout << "\n A flight with this ID is already in the record .try another ID." << endl;
            return;
        }

        Node* z = new Node(ID, sr, ds, aline, dh, dm, ah, am, pri, type);
        Node* y = nullptr;
        Node* x = root;

        while (x != nullptr)
        {
            y = x;

            if (z->flightID < x->flightID)
                x = x->left;
            else
                x = x->right;
        }

        z->p = y;

        if (y == nullptr)
            root = z;
        else if (z->flightID < y->flightID)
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
        cout << "Flight removed from the record successfully" << endl;
    }

    void updateFlight(int flightID)
    {
        Node* temp = search(flightID);

        if (temp == nullptr)
        {
            cout << "Flight not found! :(" << endl;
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
            temp->status = "Cancelled";
            temp->delayMinutes = 0;
            cout << "Flight has been cancelled ." << endl;
        }
        else if (choice == 2 || choice == 3)
        {
            if (temp->status == "Cancelled")
            {
                cout << "The flight is cancelled " << endl;
                return;
            }

            int delayhrs, delaymins;
            cout << "Enter hours: ";
            cin >> delayhrs;
            cout << "Enter minutes: ";
            cin >> delaymins;

           
            int changeMinutes = delayhrs * 60 + delaymins;
            int departure = temp->depHours * 60 + temp->depMins;

            if (choice == 2)
            {
                departure += changeMinutes;
                temp->status = "Delayed";
                temp->delayMinutes = changeMinutes;
            }
            else
            {
                departure -= changeMinutes;
                temp->status = "Early";
                temp->delayMinutes = 0;
            }

            departure = (departure % 1440 + 1440) % 1440;
            int arrival = (departure + temp->flightdur) % 1440;

            temp->depHours = departure / 60;
            temp->depMins = departure % 60;
            temp->arrHours = arrival / 60;
            temp->arrMins = arrival % 60;
            temp->ETAHours = temp->arrHours;
            temp->ETAMins = temp->arrMins;

            cout << "Flight updated ." << endl;
            cout << "New departure Time: " << setfill('0') << setw(2) << temp->depHours << ":" << setw(2) << temp->depMins << endl;
            cout << "New Arrival Time: " << setw(2) << temp->arrHours << ":" << setw(2) << temp->arrMins << endl;
            cout << "Flight Status: " << temp->status << endl;
            if (temp->status == "Delayed")
                cout << "Departure Delay: " << temp->delayMinutes << " minutes" << endl;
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

        if (z->status == "Cancelled")
        {
            cout << "\nFlight Status: Cancelled" << endl;
            cout << "ETA cannot be calculated for a cancelled flight" << endl;
            return;
        }

        cout << "\n FLIGHT ETA DETAILS" << endl;
        cout << "Flight ID: " << z->flightID << endl;
        cout << "Departure Time: " << setfill('0') << setw(2) << z->depHours << ":" << setw(2) << z->depMins << endl;
        cout << "ETA: " << setw(2) << z->ETAHours << ":" << setw(2) << z->ETAMins << endl;
        cout << "Flight Duration: " << z->flightdur / 60 << "h " << z->flightdur % 60 << "m" << endl;
        cout << "Updated Arrival Time: " << setw(2) << z->arrHours << ":" << setw(2) << z->arrMins << endl;
        cout << "Flight Status: " << z->status << endl;

        if (z->status == "Delayed")
            cout << "Departure Delay: " << z->delayMinutes << " minutes" << endl;
     
    }

    void analysis(Node* x, int& domTotal, int& domOnTime, int& domEarly, int& domDelayed, int& domDelayTotal, int& domDelayedCount,
        int& intTotal, int& intOnTime, int& intEarly, int& intDelayed, int& intDelayTotal, int& intDelayedCount)
    {
        if (x == nullptr)
            return;
        if (x->status == "On-Time" || x->status == "Early" || x->status == "Delayed")
        {
            if (x->flightType == "Domestic")
            {
                domTotal++;

                if (x->status == "On-Time")
                    domOnTime++;
                else if (x->status == "Early")
                    domEarly++;
                else if (x->status == "Delayed")
                {
                    domDelayed++;
                    domDelayTotal += x->delayMinutes;
                    domDelayedCount++;
                }
            }
            else if (x->flightType == "International")
            {
                intTotal++;

                if (x->status == "On-Time")
                    intOnTime++;
                else if (x->status == "Early")
                    intEarly++;
                else if (x->status == "Delayed")
                {
                    intDelayed++;
                    intDelayTotal += x->delayMinutes;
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
                cout << "Both have the same delay average ." << endl;
        }
        
    }

    void inorder(Node* x)
    {
        if (x != nullptr)
        {
            inorder(x->left);

            cout << "\nFlight ID: " << x->flightID << " ";

            inorder(x->right);
        }
    }

    void display()
    {
        cout << "display of all flights (ascending by ID):\n";
        inorder(root);

    }

    void saveToFile(Node* x, ofstream& fout)
    {
        if (x != nullptr)
        {
            saveToFile(x->left, fout);

            fout << x->flightID << " " << x->src << " " << x->dest << " " << x->airline << " " << x->depHours << " " << x->depMins << " "
                << x->arrHours << " " << x->arrMins << " " << x->price << " " << x->flightType
                << " " << x->delayMinutes << " " << x->status << endl;
            saveToFile(x->right, fout);
        }
    }

    void saveFlights()
    {
        ofstream fout("flights.txt");
        saveToFile(root, fout);
        fout.close();
    }

    void loadFlights()
    {
        ifstream fin("flights.txt");
        int ID, dh, dm, ah, am, pri, delay;
        string sr, ds, aline, flightType, status;
        int count = 0;

        while (fin >> ID >> sr >> ds >> aline >> dh >> dm >> ah >> am >> pri >> flightType >> delay >> status)
        {
            if (search(ID) == nullptr)
            {
                insert(ID, sr, ds, aline, dh, dm, ah, am, pri, flightType);

                Node* temp = search(ID);
                temp->status = status;
                temp->delayMinutes = delay;
                count++;
            }
        }

        fin.close();
    }
};

int main()
{
    BST tree;
    tree.loadFlights();

    int flightID, price;
    string src, dest, airline, flightType;

    int dhrs, dmins;
    int ahrs = 0, amins = 0;

    char colon;
    int choice;

    do
    {
        cout << "\nFLIGHT MANAGEMENT SYSTEM " << endl;
        cout << "\n1. Add a new flight" << endl;
        cout << "2. Search flight by ID" << endl;
        cout << "3. Delete flight by ID" << endl;
        cout << "4. Update flight by ID" << endl;
        cout << "5. Display all flights" << endl;
        cout << "6. Calculate flight duration and ETA" << endl;
        cout << "7. Flights Performance Analysis" << endl;
        cout << "8. Save flights to file" << endl;
        cout << "9. Load flights from file" << endl;
        cout << "0. Exit" << endl;

        cout << "\nEnter your choice: ";
        cin >> choice;

        switch (choice)
        {
        case 1:
        {
            cout << "\nEnter flight ID: ";
            cin >> flightID;

            cout << "Enter source city: ";
            cin >> src;

            cout << "Enter destination city: ";
            cin >> dest;

            cout << "Enter airline: ";
            cin >> airline;

            cout << "Enter departure time (HH:MM): ";
            cin >> dhrs >> colon >> dmins;

            cout << "Enter arrival time (HH:MM): ";
            cin >> ahrs >> colon >> amins;

            cout << "Enter ticket price in PKR: ";
            cin >> price;

            cout << "Enter your flight type (International/Domestic): ";
            cin >> flightType;


            tree.insert(flightID, src, dest, airline, dhrs, dmins, ahrs, amins, price, flightType);

            break;
        }

        case 2:
            cout << "\nEnter flight ID: ";
            cin >> flightID;

            if (tree.search(flightID) == nullptr)
                cout << "\nThe flight does not exist in the record. :(" << endl;
            else
                cout << "\nThe flight exists in the record" << endl;
            break;

        case 3:
            cout << "\nEnter flight id to delete: ";
            cin >> flightID;
            tree.deletekey(flightID);
            break;

        case 4:
            cout << "\nEnter flight id to update: ";
            cin >> flightID;
            tree.updateFlight(flightID);
            break;

        case 5:
            tree.display();
            break;

        case 6:
            cout << "\nEnter flight id ";
            cin >> flightID;
            tree.flightdurETA(flightID);
            break;

        case 7:
            tree.flightPerformance();
            break;

        case 8:
            tree.saveFlights();
            break;

        case 9:
            tree.loadFlights();
            break;

        case 0:

            break;

        default:
            cout << "\nInvalid choice :( " << endl;
            break;
        }

    } while (choice != 0);

    return 0;
}
