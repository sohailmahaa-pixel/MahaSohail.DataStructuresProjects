#include<iostream>
#include<fstream>
#include<iomanip>
using namespace std;

struct Flight
{
	int flightID;
	string src;
	string dest;
	string airline;

	int depHours;
	int depMins;
	int arrHours;
	int arrMins;

	int flightdur;
	int price;
	int delaymins;
	string status;
	int priority;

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
		priority = 0;	
	}

	Flight(int ID, string sr, string des, string aline, int dhrs, int dmins, int ahrs, int amins, int pri, string s, int dly)
	{
		flightID = ID;
		src = sr;
		dest = des;
		airline = aline;
		depHours = dhrs;
		depMins = dmins;
		arrHours = ahrs;
		arrMins = amins;
		flightdur = flightduration(dhrs, dmins, ahrs, amins);
		price = pri;
		delaymins = dly;
		status = s;
		priority = priorityscore();

		 

		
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

	int flightduration(int dhrs, int dmins, int ahrs, int amins)
	{

		int departure = dhrs * 60 + dmins;
		int arrival = ahrs * 60 + amins;

		if (arrival < departure)
			arrival += 1440;

		return arrival - departure;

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
	

	void BuildHeap(Flight A[], int n, int &heapSize)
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


	void IncreaseKey(Flight A[], int i, int key)
	{
		if (key < A[i].priority)
			return;

		A[i].priority = key;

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
		heapSize++;

		A[heapSize] = key;

		IncreaseKey(A, heapSize, A[heapSize].priority);
	}

	int Search(Flight A[], int key, int heapSize)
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
	void RegisterFlight(Flight A[], int& heapSize)
	{
		int id, dhrs, dmins, ahrs, amins, pr, s, dlymins = 0;
		string sr, des, aline, status;
		char colon;

		cout << "Enter flight ID to register: ";
		cin >> id;

		int search = Search(A, id, heapSize);

		if (search != -1)
		{
			cout << "Duplicate ID cannot be entered." << endl;
			return;
		}

		if (heapSize >= 99)
		{
			cout << "Heap is full ." << endl;
			return;
		}

		cout << "Enter source: ";
		cin >> sr;

		cout << "Enter destination: ";
		cin >> des;

		cout << "Enter airline: ";
		cin >> aline;

		cout << "Enter departure time (HH:MM): ";
		cin >> dhrs >> colon >> dmins;

		cout << "Enter arrival time (HH:MM): ";
		cin >> ahrs >> colon >> amins;

		cout << "Enter ticket price in PKR: ";
		cin >> pr;

		cout << "Is flight scheduled or delayed? (1 = Scheduled, 2 = Delayed): ";
		cin >> s;

		if (s == 1)
			status = "Scheduled";
		else if (s == 2)
		{
			status = "Delayed";

			cout << "Enter DELAY MINUTES: ";
			cin >> dlymins;

			if (dlymins < 1 || dlymins > 99)
			{
				cout << "Invalid delay minutes :(" << endl;
				return;
			}
		}
		else
		{
			cout << "Invalid choice :(" << endl;
			return;
		}

		heapSize++;

		A[heapSize].flightID = id;
		A[heapSize].src = sr;
		A[heapSize].dest = des;
		A[heapSize].airline = aline;

		A[heapSize].depHours = dhrs;
		A[heapSize].depMins = dmins;

		A[heapSize].arrHours = ahrs;
		A[heapSize].arrMins = amins;

		A[heapSize].flightdur =
			A[heapSize].flightduration(dhrs, dmins, ahrs, amins);

		A[heapSize].price = pr;
		A[heapSize].status = status;
		A[heapSize].delaymins = dlymins;

		A[heapSize].priority = A[heapSize].priorityscore();

		IncreaseKey(A, heapSize, A[heapSize].priority);

		cout << "Flight registered successfully" << endl;
	}

	void viewNextFlight(Flight A[], int heapSize)
	{
		if (heapSize < 1)
		{
			cout << "No flights availabe :(" << endl;
			return;
		}

		cout << "The next flight ready to take off is: "
			<< A[1].flightID << endl;

		cout << "Priority Score: " << A[1].priority << endl;
	}

	void ClearFlight(Flight A[], int& heapSize)
	{
		if (heapSize < 1)
		{
			cout << "No flights available :(" << endl;
			return;
		}

		ExtractMax(A, heapSize);

		cout << "The flight with highest priority has taken-off ." << endl;
	}

	void DeclareEmergency(Flight A[], int heapSize)
	{
		int id;

		cout << "Enter Flight ID: ";
		cin >> id;

		int i = Search(A, id, heapSize);

		if (i == -1)
		{
			cout << "Flight ID is not in the record " << endl;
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

		IncreaseKey(A, i, newScore);
	}

	void ReportFlightDelay(Flight A[], int heapSize)
	{
		int id, addDelaymins;
		cout << "Enter Flight ID";
		cin >> id;

		int i = Search(A, id, heapSize);
		if (i == -1)
		{
			cout << "Flight ID is not in the record!" << endl;
			return;
		}

		cout << "Enter your flight delay in minutes: ";
		cin >> addDelaymins;
		if (addDelaymins < 1 || A[i].delaymins + addDelaymins > 99)
		{
			cout << "Delay less than 1 minute and greater than 99 minutes is invalid. " << endl;
			return;
		}
		A[i].delaymins += addDelaymins;

		if (A[i].status == "Scheduled")
		{
			A[i].status = "Delayed";
		}

		int newScore = A[i].priorityscore();

		IncreaseKey(A, i, newScore);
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

	void LoadFlights(Flight A[], int& heapSize)
	{
		ifstream fin("priority_flights.txt");

		if (!fin)
			return;

		int id, dhrs, dmins, ahrs, amins, pr, dly;
		string sr, des, aline, status;

		while (fin >> id >> sr >> des >> aline
			>> dhrs >> dmins >> ahrs >> amins
			>> pr >> status >> dly)
		{
			if (heapSize >= 99)
				break;

			heapSize++;

			A[heapSize].flightID = id;
			A[heapSize].src = sr;
			A[heapSize].dest = des;
			A[heapSize].airline = aline;

			A[heapSize].depHours = dhrs;
			A[heapSize].depMins = dmins;
			A[heapSize].arrHours = ahrs;
			A[heapSize].arrMins = amins;

			A[heapSize].flightdur =
				A[heapSize].flightduration(dhrs, dmins, ahrs, amins);

			A[heapSize].price = pr;
			A[heapSize].status = status;
			A[heapSize].delaymins = dly;

			A[heapSize].priority = A[heapSize].priorityscore();
		}

		fin.close();

		BuildHeap(A, heapSize, heapSize);
	}

	void SaveFlights(Flight A[], int heapSize)
	{
		ofstream fout("priority_flights.txt");

		for (int i = 1; i <= heapSize; i++)
		{
			fout << A[i].flightID << " " << A[i].src << " " << A[i].dest << " " << A[i].airline << " " << A[i].depHours << " " 
				<< A[i].depMins << " " << A[i].arrHours << " " << A[i].arrMins << " " << A[i].price << " " << A[i].status << " "
				<< A[i].delaymins << endl;
		}

		fout.close();
	}
	int main()
	{

		Flight F[100];
		int heapSize=0;
		int choice;
	
		char colon;

		LoadFlights(F, heapSize);
		do
		{
			cout << "\n RUNWAY COMMAND" << endl;
			cout << " 1. Register flight " << endl;
			cout << " 2. View next flight " << endl;
			cout << " 3. Clear flight for takeoff " << endl;
			cout << " 4. Declare emergency " << endl;
			cout << " 5. Report flight Delay " << endl;
			cout << " 6. Display Departure Board " << endl;
			cout << " 7. Save flights" << endl;
			cout << " 8. Load flights" << endl;
			cout << " 0. Exit" << endl;

			cout << "\n Enter your choice: ";
			cin >> choice;

			switch (choice)

			{
			case 1:
				RegisterFlight(F, heapSize);
				break;

			case 2:
				viewNextFlight(F,heapSize);
				break;

			case 3:
				ClearFlight(F, heapSize);
				break;

			case 4:
				DeclareEmergency(F, heapSize);
				break;

			case 5:
				ReportFlightDelay(F, heapSize);
				break;

			case 6:
				DisplayFlight(F, heapSize);
				break;

			case 7:
				SaveFlights(F, heapSize);
				break;

			case 8:
				LoadFlights(F, heapSize);
				break;

			case 0:
				break;

			default:
				cout << "Invalid choice :( " << endl;
				break;
			}

		} while (choice != 0);

	}
