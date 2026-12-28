#include <iostream>
#include <fstream>
#include <string>

using namespace std;

class LoanRecord {
private:
    int memberId;
    bool issued;
    int dueDays;

public:
    LoanRecord() : memberId(0), issued(false), dueDays(0) {}

    void issueTo(int mId, int days) {
        memberId = mId;
        issued = true;
        dueDays = days;
    }

    void returnItem() {
        memberId = 0;
        issued = false;
        dueDays = 0;
    }

    bool isIssued() const { return issued; }
    int getMemberId() const { return memberId; }
    int getDueDays() const { return dueDays; }
};

class Member {
private:
    int memberId;
    string name;

public:
    Member() : memberId(0), name("Unknown") {}
    Member(int id, const string& memberName) : memberId(id), name(memberName) {}

    int getId() const { return memberId; }
    string getName() const { return name; }
};

class LibraryItem {
protected:
    int itemId;
    string title;
    LoanRecord loan;        // Composition: LoanRecord belongs to LibraryItem
    Member* borrower;       // Aggregation: Member exists independently

public:
    static int totalItems;

    LibraryItem() : itemId(0), title("Untitled"), borrower(nullptr) {
        totalItems++;
    }

    LibraryItem(int id, const string& itemTitle)
        : itemId(id), title(itemTitle), borrower(nullptr) {
        totalItems++;
    }

    virtual ~LibraryItem() {
        totalItems--;
    }

    int getId() const { return itemId; }
    string getTitle() const { return title; }
    bool isIssued() const { return loan.isIssued(); }

    void issueItem(Member* member, int days) {
        if (member == nullptr || loan.isIssued() || days <= 0) {
            cout << "Cannot issue item.\n";
            return;
        }
        borrower = member;
        loan.issueTo(member->getId(), days);
        cout << "Item issued.\n";
    }

    void returnItem() {
        if (!loan.isIssued()) {
            cout << "Item is already available.\n";
            return;
        }
        loan.returnItem();
        borrower = nullptr;
        cout << "Item returned.\n";
    }

    virtual string getType() const = 0;
    virtual double calculateLateFee(int extraDays) const = 0;
    virtual string serialize() const = 0;

    virtual void display() const {
        cout << "ID: " << itemId
             << " | Type: " << getType()
             << " | Title: " << title
             << " | Status: " << (loan.isIssued() ? "Issued" : "Available");
        if (loan.isIssued()) {
            cout << " | Borrower: " << (borrower ? borrower->getName() : "ID " + to_string(loan.getMemberId()))
                 << " | Due: " << loan.getDueDays() << "d";
        }
        cout << "\n";
    }
};

int LibraryItem::totalItems = 0;

class Book : public LibraryItem {
private:
    string author;

public:
    Book(int id, const string& itemTitle, const string& authorName)
        : LibraryItem(id, itemTitle), author(authorName) {}

    string getType() const override { return "Book"; }

    double calculateLateFee(int extraDays) const override {
        return extraDays * 25.0;
    }

    string serialize() const override {
        return "BOOK|" + to_string(itemId) + "|" + title + "|" + author + "|" +
               to_string(loan.isIssued() ? 1 : 0) + "|" +
               to_string(loan.getMemberId()) + "|" + to_string(loan.getDueDays());
    }
};

class Magazine : public LibraryItem {
private:
    int issueNumber;

public:
    Magazine(int id, const string& itemTitle, int issueNo)
        : LibraryItem(id, itemTitle), issueNumber(issueNo) {}

    string getType() const override { return "Magazine"; }

    double calculateLateFee(int extraDays) const override {
        return extraDays * 15.0;
    }

    string serialize() const override {
        return "MAG|" + to_string(itemId) + "|" + title + "|" + to_string(issueNumber) + "|" +
               to_string(loan.isIssued() ? 1 : 0) + "|" +
               to_string(loan.getMemberId()) + "|" + to_string(loan.getDueDays());
    }
};

class Library {
private:
    static const int MAX_MEMBERS = 50;
    static const int MAX_ITEMS = 100;

    Member members[MAX_MEMBERS];
    int memberCount;

    LibraryItem* items[MAX_ITEMS];
    int itemCount;

    Member* findMember(int id) {
        for (int i = 0; i < memberCount; i++) {
            if (members[i].getId() == id) {
                return &members[i];
            }
        }
        return nullptr;
    }

    int findItemIndex(int id) const {
        for (int i = 0; i < itemCount; i++) {
            if (items[i] != nullptr && items[i]->getId() == id) {
                return i;
            }
        }
        return -1;
    }

    int readInt(const string& prompt) const {
        int val;
        while (true) {
            cout << prompt;
            if (cin >> val) {
                cin.ignore(10000, '\n');
                return val;
            }
            cout << "Invalid integer.\n";
            cin.clear();
            cin.ignore(10000, '\n');
        }
    }

public:
    Library() : memberCount(0), itemCount(0) {
        members[memberCount++] = Member(1, "Zainab Tariq");
        members[memberCount++] = Member(2, "Usman Ghani");
    }

    ~Library() {
        for (int i = 0; i < itemCount; i++) {
            delete items[i];
            items[i] = nullptr;
        }
    }

    void addItem() {
        if (itemCount >= MAX_ITEMS) {
            cout << "Catalog full.\n";
            return;
        }

        int id = readInt("Item ID: ");
        if (id <= 0 || findItemIndex(id) != -1) {
            cout << "Invalid or duplicate ID.\n";
            return;
        }

        string title;
        cout << "Title: ";
        getline(cin, title);

        cout << "1. Book  2. Magazine\n";
        int type = readInt("Choice: ");
        if (type == 1) {
            string author;
            cout << "Author: ";
            getline(cin, author);
            items[itemCount++] = new Book(id, title, author);
        } else if (type == 2) {
            int issueNo = readInt("Issue Number: ");
            if (issueNo <= 0) {
                cout << "Invalid issue number.\n";
                return;
            }
            items[itemCount++] = new Magazine(id, title, issueNo);
        } else {
            cout << "Invalid type.\n";
            return;
        }
        cout << "Item added.\n";
    }

    void displayAll() const {
        if (itemCount == 0) {
            cout << "No items in catalog.\n";
            return;
        }
        for (int i = 0; i < itemCount; i++) {
            items[i]->display();
        }
    }

    void searchItem() const {
        int id = readInt("Enter Item ID: ");
        int idx = findItemIndex(id);
        if (idx == -1) {
            cout << "Item not found.\n";
            return;
        }
        items[idx]->display();
    }

    void issueCatalogItem() {
        int id = readInt("Item ID: ");
        int idx = findItemIndex(id);
        if (idx == -1) {
            cout << "Item not found.\n";
            return;
        }
        int memberId = readInt("Member ID (1/2): ");
        Member* m = findMember(memberId);
        if (m == nullptr) {
            cout << "Member not found.\n";
            return;
        }
        int days = readInt("Loan Days: ");
        items[idx]->issueItem(m, days);
    }

    void returnCatalogItem() {
        int id = readInt("Item ID: ");
        int idx = findItemIndex(id);
        if (idx == -1) {
            cout << "Item not found.\n";
            return;
        }
        items[idx]->returnItem();
        int extraDays = readInt("Extra overdue days (0 if on time): ");
        if (extraDays > 0) {
            cout << "Fine: " << items[idx]->calculateLateFee(extraDays) << "\n";
        }
    }

    void saveCatalog(const string& filename = "library_catalog.txt") const {
        ofstream out(filename.c_str());
        if (!out) {
            cout << "Failed to open file.\n";
            return;
        }
        out << itemCount << "\n";
        for (int i = 0; i < itemCount; i++) {
            out << items[i]->serialize() << "\n";
        }
        out.close();
        cout << "Saved to " << filename << ".\n";
    }

    void loadCatalog(const string& filename = "library_catalog.txt") {
        ifstream in(filename.c_str());
        if (!in) return;

        for (int i = 0; i < itemCount; i++) {
            delete items[i];
            items[i] = nullptr;
        }
        itemCount = 0;

        int count = 0;
        if (!(in >> count)) return;
        in.ignore(10000, '\n');

        for (int i = 0; i < count && itemCount < MAX_ITEMS; i++) {
            string line;
            if (!getline(in, line)) break;

            string parts[7];
            int idx = 0;
            string cur = "";
            for (size_t c = 0; c < line.size(); c++) {
                if (line[c] == '|') {
                    if (idx < 7) parts[idx++] = cur;
                    cur = "";
                } else {
                    cur += line[c];
                }
            }
            if (idx < 7) parts[idx] = cur;

            string type = parts[0];
            int id = stoi(parts[1]);
            string title = parts[2];
            int issuedFlag = stoi(parts[4]);
            int memberId = stoi(parts[5]);
            int dueDays = stoi(parts[6]);

            LibraryItem* item = nullptr;
            if (type == "BOOK") item = new Book(id, title, parts[3]);
            else if (type == "MAG") item = new Magazine(id, title, stoi(parts[3]));

            if (item != nullptr) {
                if (issuedFlag == 1) {
                    item->issueItem(findMember(memberId), dueDays);
                }
                items[itemCount++] = item;
            }
        }
        in.close();
    }

    void run() {
        loadCatalog();
        while (true) {
            cout << "\n1. Add Item\n"
                 << "2. Display All\n"
                 << "3. Search Item\n"
                 << "4. Issue Item\n"
                 << "5. Return Item\n"
                 << "6. Save Catalog\n"
                 << "0. Exit\n";
            int choice = readInt("Choice: ");

            if (choice == 1) addItem();
            else if (choice == 2) displayAll();
            else if (choice == 3) searchItem();
            else if (choice == 4) issueCatalogItem();
            else if (choice == 5) returnCatalogItem();
            else if (choice == 6) saveCatalog();
            else if (choice == 0) {
                saveCatalog();
                break;
            } else {
                cout << "Invalid choice.\n";
            }
        }
    }
};

int main() {
    Library lib;
    lib.run();
    return 0;
}
