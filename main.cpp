// Library Management System: an OOP project in C++17.
// Demonstrates classes, inheritance, polymorphism, encapsulation, exceptions and the STL.
#include <iostream>
#include <memory>
#include <vector>
#include <map>
#include <string>
#include <stdexcept>
#include <algorithm>
using namespace std;

class Item {  // abstract base class
protected:
    int id_; string title_; bool borrowed_ = false;
public:
    Item(int id, string title) : id_(id), title_(move(title)) {}
    virtual ~Item() = default;
    virtual string kind() const = 0;
    virtual int loanDays() const = 0;      // polymorphic: differs per subclass
    virtual double lateFeePerDay() const = 0;
    int id() const { return id_; }
    const string& title() const { return title_; }
    bool borrowed() const { return borrowed_; }
    void setBorrowed(bool b) { borrowed_ = b; }
    string describe() const {
        return "#" + to_string(id_) + " [" + kind() + "] " + title_ + (borrowed_ ? " (borrowed)" : " (available)");
    }
};

class Book : public Item {
    string author_;
public:
    Book(int id, string t, string author) : Item(id, move(t)), author_(move(author)) {}
    string kind() const override { return "Book by " + author_; }
    int loanDays() const override { return 21; }
    double lateFeePerDay() const override { return 0.50; }
};

class Magazine : public Item {
    int issue_;
public:
    Magazine(int id, string t, int issue) : Item(id, move(t)), issue_(issue) {}
    string kind() const override { return "Magazine issue " + to_string(issue_); }
    int loanDays() const override { return 7; }
    double lateFeePerDay() const override { return 0.25; }
};

class DVD : public Item {
public:
    using Item::Item;
    string kind() const override { return "DVD"; }
    int loanDays() const override { return 3; }
    double lateFeePerDay() const override { return 1.00; }
};

class Member {
    string name_; vector<int> borrowed_; static constexpr size_t kMax = 3;
public:
    explicit Member(string n) : name_(move(n)) {}
    const string& name() const { return name_; }
    const vector<int>& borrowed() const { return borrowed_; }
    bool canBorrow() const { return borrowed_.size() < kMax; }
    void add(int id) { borrowed_.push_back(id); }
    void remove(int id) { borrowed_.erase(std::remove(borrowed_.begin(), borrowed_.end(), id), borrowed_.end()); }
};

class LibraryError : public runtime_error { using runtime_error::runtime_error; };

class Library {
    vector<unique_ptr<Item>> items_;
    map<string, Member> members_;
    Item& find(int id) {
        for (auto& i : items_) if (i->id() == id) return *i;
        throw LibraryError("No item with id " + to_string(id));
    }
    Member& member(const string& n) {
        auto it = members_.find(n);
        if (it == members_.end()) throw LibraryError("Unknown member " + n);
        return it->second;
    }
public:
    void addItem(unique_ptr<Item> i) { items_.push_back(move(i)); }
    void addMember(const string& n) { members_.emplace(n, Member(n)); }
    void borrow(const string& who, int id) {
        Member& m = member(who); Item& it = find(id);
        if (it.borrowed()) throw LibraryError(it.title() + " is already borrowed");
        if (!m.canBorrow()) throw LibraryError(who + " reached the limit of 3 items");
        it.setBorrowed(true); m.add(id);
        cout << who << " borrowed \"" << it.title() << "\" for " << it.loanDays() << " days\n";
    }
    double giveBack(const string& who, int id, int daysKept) {
        Member& m = member(who); Item& it = find(id);
        if (!it.borrowed() || count(m.borrowed().begin(), m.borrowed().end(), id) == 0)
            throw LibraryError(who + " did not borrow item " + to_string(id));
        it.setBorrowed(false); m.remove(id);
        int late = max(0, daysKept - it.loanDays());
        double fee = late * it.lateFeePerDay();
        cout << who << " returned \"" << it.title() << "\" after " << daysKept << " days, late fee: $" << fee << "\n";
        return fee;
    }
    void list() const { for (auto& i : items_) cout << "  " << i->describe() << "\n"; }
};

int main() {
    Library lib;
    lib.addItem(make_unique<Book>(1, "Introduction to Algorithms", "Cormen et al."));
    lib.addItem(make_unique<Book>(2, "Clean Code", "Robert C. Martin"));
    lib.addItem(make_unique<Magazine>(3, "Wired", 42));
    lib.addItem(make_unique<DVD>(4, "The Imitation Game"));
    lib.addMember("Amin"); lib.addMember("Sara");

    cout << "Catalog:\n"; lib.list();
    cout << "\n";
    lib.borrow("Amin", 1);
    lib.borrow("Amin", 4);
    try { lib.borrow("Sara", 1); } catch (const LibraryError& e) { cout << "Error: " << e.what() << "\n"; }
    try { lib.borrow("Sara", 99); } catch (const LibraryError& e) { cout << "Error: " << e.what() << "\n"; }
    lib.giveBack("Amin", 4, 5);   // DVD: 3 day loan, 2 days late
    lib.giveBack("Amin", 1, 10);  // Book: on time
    try { lib.giveBack("Sara", 2, 1); } catch (const LibraryError& e) { cout << "Error: " << e.what() << "\n"; }
    cout << "\nCatalog:\n"; lib.list();
}
