#include <iostream>
#include <fstream>
#include <string>
#include <cstring>
#include <vector>
#include <algorithm>
#include <stdexcept>
using namespace std;

class ProjectException : public runtime_error {
public:
    ProjectException(string msg) : runtime_error(msg) {}
};

template<class T>
void showTotal(T n) {
    cout << "Completed Records: " << n << endl;
}

template<class T>
class Summary {
public:
    void display(T cost) {
        cout << "Total Cost: Rs. " << cost << endl;
    }
};

class ConservationWork {
private:
    int workID;
    string siteName, workType, workDate, status;
    double cost;

    struct FileRecord {
        int id;
        char site[50], type[50], date[20], status[30];
        double cost;
    };

    FileRecord toFile() const {
        FileRecord r = {};
        r.id = workID;
        strncpy(r.site, siteName.c_str(), 49);
        strncpy(r.type, workType.c_str(), 49);
        strncpy(r.date, workDate.c_str(), 19);
        strncpy(r.status, status.c_str(), 29);
        r.cost = cost;
        return r;
    }

public:
    static int totalRecords;

    ConservationWork() : workID(0), cost(0) {}

    ConservationWork(int id, string s, string t, string d,
                     double c, string st) {
        workID=id; siteName=s; workType=t;
        workDate=d; cost=c; status=st;
    }

    ConservationWork(const ConservationWork &w) {
        workID=w.workID; siteName=w.siteName;
        workType=w.workType; workDate=w.workDate;
        cost=w.cost; status=w.status;
    }

    virtual ~ConservationWork() {}

    int getID() const { return workID; }
    string getStatus() const { return status; }
    void setStatus(string s) { status=s; }

    inline void displayID() {
        cout << "Work ID: " << workID << endl;
    }

    virtual void showWorkType() {
        cout << "Work Type: " << workType << endl;
    }

    friend void displayRecord(const ConservationWork &w);

    friend ostream& operator<<(ostream &out, const ConservationWork &w) {
        out << "\nID: " << w.workID
            << "\nSite: " << w.siteName
            << "\nType: " << w.workType
            << "\nDate: " << w.workDate
            << "\nCost: Rs. " << w.cost
            << "\nStatus: " << w.status << endl;
        return out;
    }

    friend istream& operator>>(istream &in, ConservationWork &w) {
        cout << "Enter Work ID: ";
        in >> w.workID;
        in.ignore();

        cout << "Enter Site Name: ";
        getline(in, w.siteName);
        cout << "Enter Work Type: ";
        getline(in, w.workType);
        cout << "Enter Date: ";
        getline(in, w.workDate);

        cout << "Enter Cost: ";
        in >> w.cost;
        in.ignore();

        cout << "Enter Status: ";
        getline(in, w.status);

        if (w.workID <= 0 || w.cost < 0)
            throw ProjectException("Invalid ID or Cost!");

        return in;
    }

    bool operator==(const ConservationWork &w) const {
        return workID == w.workID;
    }

    bool operator<(const ConservationWork &w) const {
        return cost < w.cost;
    }

    double operator+(const ConservationWork &w) const {
        return cost + w.cost;
    }

    operator double() const { return cost; }

    static void saveAll(vector<ConservationWork> &v) {
        ofstream file("records.dat", ios::binary);
        if (!file) throw ProjectException("File error!");

        for (auto &w : v) {
            FileRecord r = w.toFile();
            file.write((char*)&r, sizeof(r));
        }

        totalRecords = v.size();
    }

    static void loadAll(vector<ConservationWork> &v) {
        ifstream file("records.dat", ios::binary);
        FileRecord r;

        while (file.read((char*)&r, sizeof(r)))
            v.push_back(ConservationWork(
                r.id, r.site, r.type, r.date, r.cost, r.status));

        totalRecords = v.size();
    }
};

int ConservationWork::totalRecords = 0;

void displayRecord(const ConservationWork &w) {
    cout << w;
}

class StructuralConservation : public ConservationWork {
public:
    void showWorkType() override {
        cout << "Structural Conservation\n";
    }
};

class PaintingConservation : public ConservationWork {
public:
    void showWorkType() override {
        cout << "Painting Conservation\n";
    }
};

void showPolymorphism() {
    ConservationWork *p;
    StructuralConservation s;
    PaintingConservation a;

    p = &s;
    p->showWorkType();
    p = &a;
    p->showWorkType();
}

void createBackup() {
    ifstream in("records.dat", ios::binary);
    if (!in) throw ProjectException("No records found!");

    ofstream out("backup.dat", ios::binary);
    if (!out) throw ProjectException("Backup failed!");

    out << in.rdbuf();
    cout << "Backup Created Successfully!\n";
}

int main() {
    vector<ConservationWork> records;
    ConservationWork::loadAll(records);
    int choice = 0;

    do {
        cout << "\n--- HERITAGE SITE CONSERVATION ---\n"
             << "1. Add Record\n2. View Records\n3. Search Record\n"
             << "4. Update Status\n5. Delete Record\n6. Sort by Cost\n"
             << "7. Count Completed\n8. Total Cost\n9. Create Backup\n"
             << "10. Polymorphism\n11. Exit\nEnter Choice: ";

        if (!(cin >> choice)) {
            cin.clear();
            cin.ignore(1000, '\n');
            cout << "Invalid Input!\n";
            continue;
        }
        cin.ignore();

        try {
            if (choice == 1) {
                ConservationWork w;
                cin >> w;

                auto it = find_if(records.begin(), records.end(),
                    [&](const ConservationWork &r) { return r == w; });

                if (it != records.end())
                    throw ProjectException("ID Already Exists!");

                records.push_back(w);
                ConservationWork::saveAll(records);
                cout << "Record Added!\n";
            }

            else if (choice == 2) {
                if (records.empty()) cout << "No Records Found!\n";
                for (auto &w : records) displayRecord(w);
            }

            else if (choice == 3) {
                int id;
                cout << "Enter ID: ";
                cin >> id;

                auto it = find_if(records.begin(), records.end(),
                    [=](const ConservationWork &w) {
                        return w.getID() == id;
                    });

                if (it == records.end())
                    throw ProjectException("Record Not Found!");

                displayRecord(*it);
            }

            else if (choice == 4) {
                int id;
                string s;
                cout << "Enter ID: ";
                cin >> id;
                cin.ignore();

                auto it = find_if(records.begin(), records.end(),
                    [=](const ConservationWork &w) {
                        return w.getID() == id;
                    });

                if (it == records.end())
                    throw ProjectException("Record Not Found!");

                cout << "Enter New Status: ";
                getline(cin, s);
                it->setStatus(s);
                ConservationWork::saveAll(records);
                cout << "Record Updated!\n";
            }

            else if (choice == 5) {
                int id;
                cout << "Enter ID: ";
                cin >> id;

                auto it = find_if(records.begin(), records.end(),
                    [=](const ConservationWork &w) {
                        return w.getID() == id;
                    });

                if (it == records.end())
                    throw ProjectException("Record Not Found!");

                records.erase(it);
                ConservationWork::saveAll(records);
                cout << "Record Deleted!\n";
            }

            else if (choice == 6) {
                sort(records.begin(), records.end());
                ConservationWork::saveAll(records);
                for (auto &w : records) displayRecord(w);
            }

            else if (choice == 7) {
                int n = count_if(records.begin(), records.end(),
                    [](const ConservationWork &w) {
                        return w.getStatus() == "Completed";
                    });
                showTotal(n);
            }

            else if (choice == 8) {
                double total = 0;
                for (auto &w : records) total += (double)w;
                Summary<double> s;
                s.display(total);
            }

            else if (choice == 9) createBackup();
            else if (choice == 10) showPolymorphism();
            else if (choice == 11) cout << "Exiting Project!\n";
            else cout << "Invalid Choice!\n";
        }

        catch (ProjectException &e) {
            cout << "Error: " << e.what() << endl;
        }
        catch (...) {
            cout << "Something Went Wrong!\n";
        }

    } while (choice != 11);

    return 0;
}
