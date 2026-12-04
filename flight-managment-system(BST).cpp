#include <iostream>
#include <fstream>
#include <sstream>
#include <string>

using namespace std;
float calculateDuration(string dep, string arr)
{
    int dh = 0, dm = 0, ah = 0, am = 0;
    char colon;
    stringstream(dep) >> dh >> colon >> dm;
    stringstream(arr) >> ah >> colon >> am;
    int depTotalMins = dh * 60 + dm;
    int arrTotalMins = ah * 60 + am;
    if (arrTotalMins < depTotalMins)
    {
        arrTotalMins += 24 * 60;
    }
    return (arrTotalMins - depTotalMins) / 60.0;
}

string calculateNewArrival(string dep, float duration)
{
    int dh = 0, dm = 0;
    char colon;

    stringstream(dep) >> dh >> colon >> dm;
    int depTotalMins = dh * 60 + dm;
    int durationMins = duration * 60 + 0.5;
    int arrTotalMins = depTotalMins + durationMins;
    arrTotalMins = arrTotalMins % (24 * 60);
    int ah = arrTotalMins / 60;
    int am = arrTotalMins % 60;

    string arrival = "";
    if (ah < 10)
        arrival += "0";
    arrival += to_string(ah);
    arrival += ":";
    if (am < 10)
        arrival += "0";
    arrival += to_string(am);
    return arrival;
}

int calculateDelayMinutes(string schedArr, string actualArr)
{
    int sh = 0, sm = 0, ah = 0, am = 0;
    char colon;
    stringstream(schedArr) >> sh >> colon >> sm;
    stringstream(actualArr) >> ah >> colon >> am;
    int schedTotalMins = sh * 60 + sm;
    int actualTotalMins = ah * 60 + am;
    if (actualTotalMins < schedTotalMins &&
        (schedTotalMins - actualTotalMins) > 12 * 60)
    {
        actualTotalMins += 24 * 60;
    }
    return actualTotalMins - schedTotalMins;
}

struct Node
{
    int flightID;
    string source;
    string destination;
    string airline;
    string dep_time;
    string arr_time;
    float flight_dur;
    int price;
    string status;

    Node* left;
    Node* right;
    Node* p;

    Node(int ID, string src, string dest, string aline,string dtime, string atime, int pri, string s)
    {
        flightID = ID;
        source = src;
        destination = dest;
        airline = aline;
        dep_time = dtime;
        arr_time = atime;
        flight_dur = calculateDuration(dtime, atime);
        price = pri;
        status = s;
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

    void insert(int ID, string src, string d, string aline,string dtime, string atime, int pri, string s)
    {
        if (search(ID) != nullptr)
        {
            cout << "Flight ID: " << ID<< " already exists!" << endl;
            return;
        }

        Node* z = new Node(ID, src, d, aline, dtime, atime, pri, s);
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
        while (x != nullptr && x->left != nullptr)
        {
            x = x->left;
        }
        return x;
    }
    Node* maximum(Node* x)
    {
        while (x != nullptr && x->right != nullptr)
        {
            x = x->right;
        }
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
            cout << "Flight ID " << flightID << " not found!" << endl;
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
        cout << "Flight ID deleted successfully." << endl;
    }

    void inorder(Node* x)
    {
        if (x != nullptr)
        {
            inorder(x->left);
            cout << "  " << x->flightID;
            inorder(x->right);
        }
    }

    void display()
    {
        if (root == nullptr)
        {
            cout << "No flight" << endl;
            return;
        }
        cout << " ALL FLIGHTS " << endl;
        cout << "Flight IDs: ";
        inorder(root);
        cout << endl;
    }
    void searchAndDisplay(int flightID)
    {
        Node* x = search(flightID);
        if (x == nullptr)
        {
            cout << "Flight ID " << flightID << " not found" << endl;
            return;
        }
        cout << "\n========== FLIGHT FOUND ==========\n";
        cout << "Flight ID: " << x->flightID << endl;
        cout << "Route: " << x->source << " to "<< x->destination << endl;
        cout << "Airline: " << x->airline << endl;
        cout << "Departure Time: " << x->dep_time << endl;
        cout << "Arrival Time: " << x->arr_time << endl;
        cout << "Duration: " << x->flight_dur << " hours" << endl;
        cout << "Price: " << x->price << " PKR" << endl;
        cout << "Status: " << x->status << endl;
        cout << "==================================\n";
    }

    void calculateETAAndDelay(int flightID)
    {
        Node* x = search(flightID);
        if (x == nullptr)
        {
            cout << "Flight ID " << flightID << " not found." << endl;
            return;
        }
        cout << "\n========== FLIGHT ETA & STATUS REPORT ==========\n";
        cout << "Flight ID: " << x->flightID << endl;
        cout << "Route: " << x->source << " to "<< x->destination << endl;
        cout << "Scheduled Departure: " << x->dep_time << endl;
        cout << "Scheduled Arrival: " << x->arr_time << endl;
        cout << "Calculated Flight Duration: "<< x->flight_dur << " hours" << endl;
        cout << "-----------------------------------------------\n";
    }

    void updateFlight(int flightID)
    {
        Node* x = search(flightID);
        if (x == nullptr)
        {
            cout << "Flight ID " << flightID<< " not found!" << endl;
            return;
        }
        int choice;
        cout << "\n========== UPDATE FLIGHT ==========\n";
        cout << "Flight ID: " << x->flightID << endl;
        cout << "Route: " << x->source << " to "<< x->destination << endl;
        cout << "Current Departure: " << x->dep_time << endl;
        cout << "Current Arrival: " << x->arr_time << endl;
        cout << "Flight Duration: " << x->flight_dur << " hours" << endl;
        cout << "Current Status: " << x->status << endl;
        cout << "\nSelect New Flight Status:\n";
        cout << "1. Scheduled\n";
        cout << "2. Delayed\n";
        cout << "3. Early\n";
        cout << "4. Cancelled"<<endl;
        cout << "Enter your choice: ";
        cin >> choice;

        switch (choice)
        {
        case 1: case 2: case 3:
        {
            string newDeparture;

            cout <<endl<< "Enter New Departure Time (HH:MM): ";
            cin >> newDeparture;
            x->dep_time = newDeparture;
            x->arr_time = calculateNewArrival(newDeparture, x->flight_dur);
            if (choice == 1)
            {
                x->status = "Scheduled";
            }
            else if (choice == 2)
            {
                x->status = "Delayed";
            }
            else
            {
                x->status = "Early";
            }
            cout << "\nFlight Updated Successfully!\n";
            cout << "Flight ID: " << x->flightID << endl;
            cout << "New Departure Time: " << x->dep_time << endl;
            cout << " Calculated Arrival: "<< x->arr_time << endl;
            cout << "Flight Duration: "<< x->flight_dur << " hours" << endl;
            cout << "New Status: " << x->status << endl;
            break;
        }

        case 4:
        {
            x->status = "Cancelled";
            cout << "\nFlight Cancelled Successfully!\n";
            cout << "Flight ID: " << x->flightID << endl;
            cout << "Status: " << x->status << endl;
            break;
        }

        default:
        {
            cout << "Invalid status choice!" << endl;
            break;
        }
        }
    }
    void displayCancelledFlights(Node* x, int& count)
    {
        if (x != nullptr)
        {
            displayCancelledFlights(x->left, count);

            if (x->status == "Cancelled" ||x->status == "cancelled")
            {
                cout.width(10);
                cout << x->flightID;
                cout.width(27);
                cout << (x->source + " -> " + x->destination);
                cout.width(18);
                cout << x->airline;
                cout.width(15);
                cout << "-";
                cout.width(15);
                cout << "CANCELLED" << endl;
                count++;
            }

            displayCancelledFlights(x->right, count);
        }
    }

    void displayDelayedFlights(Node* x, int& count)
    {
        if (x != nullptr)
        {
            displayDelayedFlights(x->left, count);
            if (x->status == "Delayed" ||x->status == "delayed")
            {
                cout.width(10);
                cout << x->flightID;
                cout.width(27);
                cout << (x->source + " -> " + x->destination);
                cout.width(18);
                cout << x->airline;
                cout.width(15);
                cout << x->dep_time;
                cout.width(15);
                cout << "DELAYED" << endl;
                count++;
            }
            displayDelayedFlights(x->right, count);
        }
    }

    void displayEarlyFlights(Node* x, int& count)
    {
        if (x != nullptr)
        {
            displayEarlyFlights(x->left, count);

            if (x->status == "Early" ||x->status == "early")
            {
                cout.width(10);
                cout << x->flightID;
                cout.width(27);
                cout << (x->source + " -> " + x->destination);
                cout.width(18);
                cout << x->airline;
                cout.width(15);
                cout << x->arr_time;
                cout.width(15);
                cout << "EARLY" << endl;
                count++;
            }
            displayEarlyFlights(x->right, count);
        }
    }

    void displayScheduledFlights(Node* x, int& count)
    {
        if (x != nullptr)
        {
            displayScheduledFlights(x->left, count);

            if (x->status == "Scheduled" ||x->status == "scheduled")
            {
                cout.width(10);
                cout << x->flightID;
                cout.width(27);
                cout << (x->source + " -> " + x->destination);
                cout.width(18);
                cout << x->airline;
                cout.width(15);
                cout << x->dep_time;
                cout.width(15);
                cout << "SCHEDULED" << endl;
                count++;
            }
            displayScheduledFlights(x->right, count);
        }
    }

    void runStatusDashboard()
    {
        if (root == nullptr)
        {
            cout << "No flights available to check status." << endl;
            return;
        }

        int cancelledCount = 0;
        int delayedCount = 0;
        int earlyCount = 0;
        int scheduledCount = 0;

        cout << "==============================================================\n";
        cout << "                   FLIGHT STATUS DASHBOARD                    \n";
        cout << "==============================================================\n";
        cout << "CANCELLED FLIGHTS"<<endl;
        cout << "--------------------------------------------------------------------------\n";
        cout.width(10);
        cout << "ID";
        cout.width(27);
        cout << "ROUTE";
        cout.width(18);
        cout << "AIRLINE";
        cout.width(15);
        cout << "TIME";
        cout.width(15);
        cout << "STATUS" << endl;
        cout << "--------------------------------------------------------------------------\n";
        displayCancelledFlights(root, cancelledCount);
        if (cancelledCount == 0)
            cout << "No cancelled flights.\n";

        cout << "\nDELAYED FLIGHTS\n";
        cout << "--------------------------------------------------------------------------\n";
        cout.width(10);
        cout << "ID";
        cout.width(27);
        cout << "ROUTE";
        cout.width(18);
        cout << "AIRLINE";
        cout.width(15);
        cout << "DEPARTURE";
        cout.width(15);
        cout << "STATUS" << endl;
        cout << "--------------------------------------------------------------------------\n";
        displayDelayedFlights(root, delayedCount);
          if (delayedCount == 0)
            cout << "No delayed flights.\n";

        cout << "\nEARLY FLIGHTS\n";
        cout << "--------------------------------------------------------------------------\n";
        cout.width(10);
        cout << "ID";
        cout.width(27);
        cout << "ROUTE";
        cout.width(18);
        cout << "AIRLINE";
        cout.width(15);
        cout << "ARRIVAL";
        cout.width(15);
        cout << "STATUS" << endl;
        cout << "--------------------------------------------------------------------------\n";
        displayEarlyFlights(root, earlyCount);
        if (earlyCount == 0)
            cout << "No early flights.\n";

        cout << "\nSCHEDULED FLIGHTS\n";
        cout << "--------------------------------------------------------------------------\n";
        cout.width(10);
        cout << "ID";
        cout.width(27);
        cout << "ROUTE";
        cout.width(18);
        cout << "AIRLINE";
        cout.width(15);
        cout << "DEPARTURE";
        cout.width(15);
        cout << "STATUS" << endl;
        cout << "--------------------------------------------------------------------------\n";
        displayScheduledFlights(root, scheduledCount);
        if (scheduledCount == 0)
            cout << "No scheduled flights.\n";
        cout << "==============================================================\n";
        cout << "                    DASHBOARD SUMMARY                         \n";
        cout << "==============================================================\n";

        cout.width(25);
        cout << "Scheduled Flights:";
        cout << scheduledCount << endl;
        cout.width(25);
        cout << "Early Flights:";
        cout << earlyCount << endl;
        cout.width(25);
        cout << "Delayed Flights:";
        cout << delayedCount << endl;
        cout.width(25);
        cout << "Cancelled Flights:";
        cout << cancelledCount << endl;
        cout.width(25);
        cout << "Total Flights:";
        cout << scheduledCount + earlyCount +delayedCount + cancelledCount << endl;
    }

    void saveToFile(Node* x, ofstream& outFile)
    {
        if (x != nullptr)
        {
            saveToFile(x->left, outFile);
            outFile << x->flightID << ","<< x->source << ","<< x->destination << ","<< x->airline << ","<< x->dep_time << ","<< x->arr_time << ","<< x->flight_dur << ","<< x->price << ","<< x->status << endl;
            saveToFile(x->right, outFile);
        }
    }

    void saveAll(string filename)
    {
        if (root == nullptr)
        {
            cout << endl << "Empty" << endl;
            return;
        }
        ofstream outFile(filename);
        if (!outFile)
        {
            cout << "Error opening file!" << endl;
            return;
        }
        saveToFile(root, outFile);
        outFile.close();
        cout << "Flights saved " << filename << endl;
    }

    void loadFromFile(string filename)
    {
        ifstream inFile(filename);
        if (!inFile)
        {
            cout << "No saved record file " << filename << endl;
            return;
        }
        string line;
        int count = 0;
        while (getline(inFile, line))
        {
            if (line.empty())
                continue;
            stringstream ss(line);
            string idStr, src, dest, aline;
            string dtime, atime, durStr, priceStr, s;
            getline(ss, idStr, ',');
            getline(ss, src, ',');
            getline(ss, dest, ',');
            getline(ss, aline, ',');
            getline(ss, dtime, ',');
            getline(ss, atime, ',');
            getline(ss, durStr, ',');
            getline(ss, priceStr, ',');
            getline(ss, s);
            int id = stoi(idStr);
            int price = stoi(priceStr);
            if (search(id) == nullptr)
            {
                insert(id, src, dest, aline,dtime, atime, price, s);
                count++;
            }
        }
        inFile.close();
        cout << "Successfully loaded " << count<< " flight records " << filename << endl;
    }
};


int main()
{
    BST tree;

    int choice;
    int flightID;
    string source;
    string destination;
    string airline;
    string dept_time;
    string arr_time;
    string status;
    int price;
    do
    {
        cout << "================================================\n";
        cout << "              FLIGHT MANAGEMENT SYSTEM           \n";
        cout << "================================================\n";
        cout << "1. Add New Flight\n";
        cout << "2. Search Flight by ID\n";
        cout << "3. Delete Flight by ID\n";
        cout << "4. Display All Flights\n";
        cout << "5. Calculate Flight Duration and ETA\n";
        cout << "6. Update Flight\n";
        cout << "7. Flight Status Dashboard (Special Feature)\n";
        cout << "8. Save Flights to File\n";
        cout << "9. Load Flights from File\n";
        cout << "0. Exit\n";
        cout << "================================================\n";

        cout << "Enter your choice: ";
        cin >> choice;
        cout << endl;
        switch (choice)
        {
        case 1:
        {
            cout << "Enter flight ID: ";
            cin >> flightID;
            if (tree.search(flightID) != nullptr)
            {
                cout << "Flight ID: " << flightID<< " already exists!" << endl;
            }
            else
            {
                cout << "Enter source city: ";
                cin >> source;
                cout << "Enter destination city: ";
                cin >> destination;
                cout << "Enter airline: ";
                cin >> airline;
                cout << "Enter departure time (HH:MM): ";
                cin >> dept_time;
                cout << "Enter arrival time (HH:MM): ";
                cin >> arr_time;
                cout << "Enter price (PKR): ";
                cin >> price;
                cout << "Enter status (Scheduled/Delayed/Cancelled): ";
                cin >> status;
                cout << endl;
                tree.insert(flightID, source, destination,airline, dept_time, arr_time,price, status);
                cout << "Flight added successfully!" << endl;
            }
            break;
        }

        case 2:
        {
            int searchID;
            cout << "Enter Flight ID to search: ";
            cin >> searchID;
            cout << endl;
            tree.searchAndDisplay(searchID);
            break;
        }

        case 3:
        {
            int deleteID;
            cout << "Enter Flight ID to delete: ";
            cin >> deleteID;
            cout << endl;
            tree.deletekey(deleteID);
            break;
        }

        case 4:
        {
            tree.display();
            break;
        }

        case 5:
        {
            int etaID;
            cout << "Enter Flight ID to calculate duration and ETA: ";
            cin >> etaID;
            cout << endl;
            tree.calculateETAAndDelay(etaID);
            break;
        }

        case 6:
        {
            int updateID;
            cout << "Enter Flight ID to update: ";
            cin >> updateID;
            cout << endl;
            tree.updateFlight(updateID);
            break;
        }

        case 7:
        {
            tree.runStatusDashboard();
            break;
        }

        case 8:
        {
            tree.saveAll("flights.txt");
            break;
        }

        case 9:
        {
            tree.loadFromFile("flights.txt");
            break;
        }

        case 0:
        {
            cout << "Exiting program" << endl;
            break;
        }

        default:
        {
            cout << "try again." << endl;
            break;
        }

        }

    } while (choice != 0);

    return 0;
}
