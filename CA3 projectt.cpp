#include <iostream>
#include <fstream>
#include <string>
#include <cstring>
#include <limits>
#include <cstdio>
using namespace std;

class ConservationWork
{
private:
    int workID;
    string siteName, workType, workDate, status;
    double cost;

    static int totalRecords;

    // Fixed-size record for binary file
    struct FileRecord
    {
        int id;
        char site[50], type[50], date[20], status[30];
        double cost;
    };

public:

    // Default constructor
    ConservationWork()
    {
        workID = 0;
        cost = 0;
    }

    // Parameterized constructor
    ConservationWork(int id, string s, string t, string d,
                     double c, string st)
    {
        workID = id;
        siteName = s;
        workType = t;
        workDate = d;
        cost = c;
        status = st;
    }

    // Copy constructor
    ConservationWork(const ConservationWork &obj)
    {
        workID = obj.workID;
        siteName = obj.siteName;
        workType = obj.workType;
        workDate = obj.workDate;
        cost = obj.cost;
        status = obj.status;
    }

    // Virtual destructor
    virtual ~ConservationWork() {}

    // Virtual function
    virtual void showWorkType() const
    {
        cout << "General Conservation Work\n";
    }

    // Inline function
    inline void displayID()
    {
        cout << "Work ID: " << workID << endl;
    }

    int getID()
    {
        return workID;
    }

    // Friend function
    friend void displayRecord(const ConservationWork &obj);

    // Operator <<
    friend ostream& operator<<(ostream &out,
                               const ConservationWork &obj)
    {
        out << "\n-----------------------------\n";
        out << "Work ID: " << obj.workID << endl;
        out << "Heritage Site: " << obj.siteName << endl;
        out << "Work Type: " << obj.workType << endl;
        out << "Work Date: " << obj.workDate << endl;
        out << "Cost: Rs. " << obj.cost << endl;
        out << "Status: " << obj.status << endl;
        out << "-----------------------------\n";

        return out;
    }

    // Operator >>
    friend istream& operator>>(istream &in,
                               ConservationWork &obj)
    {
        cout << "Enter Work ID: ";
        in >> obj.workID;
        in.ignore(numeric_limits<streamsize>::max(), '\n');

        cout << "Enter Heritage Site Name: ";
        getline(in, obj.siteName);

        cout << "Enter Work Type: ";
        getline(in, obj.workType);

        cout << "Enter Work Date: ";
        getline(in, obj.workDate);

        cout << "Enter Cost: ";
        in >> obj.cost;
        in.ignore(numeric_limits<streamsize>::max(), '\n');

        cout << "Enter Status: ";
        getline(in, obj.status);

        return in;
    }

    // Operator ==
    bool operator==(const ConservationWork &obj) const
    {
        return workID == obj.workID;
    }

    // Operator <
    bool operator<(const ConservationWork &obj) const
    {
        return cost < obj.cost;
    }

    // Additional operator +
    double operator+(const ConservationWork &obj) const
    {
        return cost + obj.cost;
    }

    // Type conversion
    operator double() const
    {
        return cost;
    }

    // Enter record details
    void addRecord(int id)
    {
        workID = id;

        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        cout << "Enter Heritage Site Name: ";
        getline(cin, siteName);

        cout << "Enter Work Type: ";
        getline(cin, workType);

        cout << "Enter Work Date: ";
        getline(cin, workDate);

        do
        {
            cout << "Enter Estimated Cost: ";
            cin >> cost;

            if (cin.fail() || cost < 0)
            {
                cout << "Invalid cost! Try again.\n";
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                cost = -1;
            }

        } while (cost < 0);

        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        cout << "Enter Status: ";
        getline(cin, status);
    }

    // Save record in binary file
    bool saveRecord()
    {
        FileRecord r{};

        r.id = workID;
        strncpy(r.site, siteName.c_str(), 49);
        strncpy(r.type, workType.c_str(), 49);
        strncpy(r.date, workDate.c_str(), 19);
        strncpy(r.status, status.c_str(), 29);
        r.cost = cost;

        ofstream file("records.dat", ios::binary | ios::app);

        if (!file)
            return false;

        file.write((char*)&r, sizeof(r));

        bool saved = file.good();
        file.close();

        if (saved)
            totalRecords++;

        return saved;
    }

    // Load records from file
    static int loadRecords(ConservationWork records[], int max)
    {
        ifstream file("records.dat", ios::binary);

        int count = 0;
        FileRecord r;

        while (file && count < max &&
               file.read((char*)&r, sizeof(r)))
        {
            r.site[49] = '\0';
            r.type[49] = '\0';
            r.date[19] = '\0';
            r.status[29] = '\0';

            records[count] = ConservationWork(
                r.id, r.site, r.type, r.date, r.cost, r.status
            );

            count++;
        }

        file.close();
        totalRecords = count;

        return count;
    }

    // Search using seekg()
    static void searchRecord(int id)
    {
        ifstream file("records.dat", ios::binary);

        FileRecord r;
        bool found = false;
        int i = 0;

        while (file)
        {
            file.seekg((streamoff)i * sizeof(r), ios::beg);

            if (!file.read((char*)&r, sizeof(r)))
                break;

            if (r.id == id)
            {
                cout << "\nRecord Found!\n";
                cout << "Work ID: " << r.id << endl;
                cout << "Heritage Site: " << r.site << endl;
                cout << "Work Type: " << r.type << endl;
                cout << "Work Date: " << r.date << endl;
                cout << "Cost: Rs. " << r.cost << endl;
                cout << "Status: " << r.status << endl;

                found = true;
                break;
            }

            i++;
        }

        if (!found)
            cout << "Record not found!\n";

        file.close();
    }

    // Update using seekp()
    static void updateRecord(int id)
    {
        fstream file("records.dat", ios::in | ios::out | ios::binary);

        if (!file)
        {
            cout << "File not found!\n";
            return;
        }

        FileRecord r;
        bool found = false;
        int i = 0;

        while (file)
        {
            file.seekg((streamoff)i * sizeof(r), ios::beg);

            if (!file.read((char*)&r, sizeof(r)))
                break;

            if (r.id == id)
            {
                cin.ignore(numeric_limits<streamsize>::max(), '\n');

                cout << "Enter New Status: ";
                string newStatus;
                getline(cin, newStatus);

                strncpy(r.status, newStatus.c_str(), 29);
                r.status[29] = '\0';

                file.seekp((streamoff)i * sizeof(r), ios::beg);
                file.write((char*)&r, sizeof(r));

                cout << "Record updated successfully!\n";
                found = true;
                break;
            }

            i++;
        }

        if (!found)
            cout << "Record not found!\n";

        file.close();
    }

    // Delete record
    static void deleteRecord(int id)
    {
        ifstream file("records.dat", ios::binary);
        ofstream temp("temp.dat", ios::binary);

        if (!file || !temp)
        {
            cout << "File error!\n";
            return;
        }

        FileRecord r;
        bool found = false;

        while (file.read((char*)&r, sizeof(r)))
        {
            if (r.id == id)
                found = true;
            else
                temp.write((char*)&r, sizeof(r));
        }

        file.close();
        temp.close();

        if (found)
        {
            remove("records.dat");
            rename("temp.dat", "records.dat");

            cout << "Record deleted successfully!\n";
        }
        else
        {
            remove("temp.dat");
            cout << "Record not found!\n";
        }
    }

    // Display total records
    static void showTotalRecords()
    {
        cout << "\nTotal Records: " << totalRecords << endl;
    }
};

// Static member definition
int ConservationWork::totalRecords = 0;


// Derived class 1
class StructuralConservation : public ConservationWork
{
public:
    void showWorkType() const override
    {
        cout << "Structural Conservation Work\n";
    }
};


// Derived class 2
class PaintingConservation : public ConservationWork
{
public:
    void showWorkType() const override
    {
        cout << "Painting Conservation Work\n";
    }
};


// Friend function
void displayRecord(const ConservationWork &obj)
{
    cout << obj;
}


// Inheritance and dynamic memory
void showPolymorphism()
{
    ConservationWork *ptr;

    ptr = new StructuralConservation;
    ptr->showWorkType();
    delete ptr;

    ptr = new PaintingConservation;
    ptr->showWorkType();
    delete ptr;
}


int main()
{
    const int MAX = 100;

    ConservationWork records[MAX];

    int count = ConservationWork::loadRecords(records, MAX);

    int choice, id;
    bool found;

    do
    {
        cout << "\n====================================\n";
        cout << " HERITAGE SITE CONSERVATION WORK LOG\n";
        cout << "====================================\n";

        cout << "1. Add New Record\n";
        cout << "2. View All Records\n";
        cout << "3. Search Record\n";
        cout << "4. Update Record\n";
        cout << "5. Show Total Records\n";
        cout << "6. Delete Record\n";
        cout << "7. Show Inheritance and Polymorphism\n";
        cout << "8. Exit\n";

        cout << "\nEnter your choice: ";
        cin >> choice;

        switch (choice)
        {
        case 1:

            if (count >= MAX)
            {
                cout << "Storage is full!\n";
                break;
            }

            cout << "Enter Work ID: ";
            cin >> id;

            if (cin.fail() || id <= 0)
            {
                cout << "Invalid Work ID!\n";
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                break;
            }

            found = false;

            for (int i = 0; i < count; i++)
            {
                if (records[i].getID() == id)
                    found = true;
            }

            if (found)
            {
                cout << "Work ID already exists!\n";
                break;
            }

            records[count].addRecord(id);

            if (records[count].saveRecord())
            {
                count++;
                cout << "Record added successfully!\n";
            }
            else
            {
                cout << "Error saving record!\n";
            }

            break;

        case 2:

            if (count == 0)
                cout << "No records available!\n";

            for (int i = 0; i < count; i++)
                cout << records[i];

            break;

        case 3:

            cout << "Enter Work ID to search: ";
            cin >> id;

            if (cin.fail())
            {
                cout << "Invalid Work ID!\n";
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                break;
            }

            ConservationWork::searchRecord(id);
            break;

        case 4:
        {
            cout << "Enter Work ID to update: ";
            cin >> id;

            if (cin.fail())
            {
                cout << "Invalid Work ID!\n";
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                break;
            }

            char confirmUpdate;

            cout << "Are you sure you want to update? (y/n): ";
            cin >> confirmUpdate;

            if (confirmUpdate == 'y' || confirmUpdate == 'Y')
            {
                ConservationWork::updateRecord(id);
                count = ConservationWork::loadRecords(records, MAX);
            }
            else
            {
                cout << "Update cancelled!\n";
            }

            break;
        }

        case 5:

            ConservationWork::showTotalRecords();
            break;

        case 6:

            cout << "Enter Work ID to delete: ";
            cin >> id;

            if (cin.fail())
            {
                cout << "Invalid Work ID!\n";
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                break;
            }

            cout << "Are you sure you want to delete? (y/n): ";

            char confirm;
            cin >> confirm;

            if (confirm == 'y' || confirm == 'Y')
            {
                ConservationWork::deleteRecord(id);
                count = ConservationWork::loadRecords(records, MAX);
            }
            else
            {
                cout << "Deletion cancelled!\n";
            }

            break;

        case 7:

            showPolymorphism();

            if (count > 0)
            {
                double amount = records[0];

                cout << "Converted Cost: Rs. " << amount << endl;
            }

            break;

        case 8:

            cout << "Thank you for using the system!\n";
            break;

        default:

            cout << "Invalid choice. Try again!\n";
        }

    } while (choice != 8);

    return 0;
}
