#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <algorithm>
using namespace std;
struct Student {
    string roll, name, dept;
    double gpa;
    vector<string> courses;
    Student() : gpa(0.0) {}
};
static vector<string> split(const string& s, char delim) {
    vector<string> parts;
    string cur;
    for (size_t i = 0; i < s.size(); i++) {
        if (s[i] == delim) {
            parts.push_back(cur);
            cur.clear();
        } else {
            cur += s[i];
        }
    }
    parts.push_back(cur);
    return parts;
}
static bool parseDouble(const string& s, double& out) {
    long long digits = 0;
    double divisor = 1.0;
    int count = 0;
    bool seenDot = false;
    for (size_t i = 0; i < s.size(); i++) {
        char c = s[i];
        if (c == '.') {
            if (seenDot) return false;
            seenDot = true;
        } else if (c >= '0' && c <= '9') {
            if (++count > 15) return false;      
            digits = digits * 10 + (c - '0');
            if (seenDot) divisor *= 10.0;
        } else {
            return false;
        }
    }
    if (count == 0) return false;
    out = (double)digits / divisor;
    return true;
}
static bool parseInt(const string& s, int& out) {
    if (s.empty() || s.size() > 9) return false;
    int v = 0;
    for (size_t i = 0; i < s.size(); i++) {
        if (s[i] < '0' || s[i] > '9') return false;
        v = v * 10 + (s[i] - '0');
    }
    out = v;
    return true;
}
static string fmtGPA(double v) {
    long long cents = (long long)(v * 100.0 + 0.5);
    long long frac = cents % 100;
    return to_string(cents / 100) + "." + (frac < 10 ? "0" : "") + to_string(frac);
}
static string pad(const string& s, size_t width) {
    return s.size() >= width ? s : s + string(width - s.size(), ' ');
}
class HashTable {
    struct Node {
        Student data;
        Node* next;
    };
    static const int SIZE = 101;
    Node* table[SIZE];
    int count;
    static int hashKey(const string& key) {
        unsigned long h = 5381;                       
        for (size_t i = 0; i < key.size(); i++)
            h = h * 33 + (unsigned char)key[i];
        return (int)(h % SIZE);
    }
public:
    HashTable() : count(0) {
        for (int i = 0; i < SIZE; i++) table[i] = nullptr;
    }
    ~HashTable() { clear(); }
    void clear() {
        for (int i = 0; i < SIZE; i++) {
            Node* p = table[i];
            while (p) {
                Node* nx = p->next;
                delete p;
                p = nx;
            }
            table[i] = nullptr;
        }
        count = 0;
    }
    bool insert(const Student& s) {
        int i = hashKey(s.roll);
        for (Node* p = table[i]; p; p = p->next)
            if (p->data.roll == s.roll) return false;    
        Node* n = new Node;
        n->data = s;
        n->next = table[i];
        table[i] = n;
        count++;
        return true;
    }
    Student* search(const string& roll) {
        for (Node* p = table[hashKey(roll)]; p; p = p->next)
            if (p->data.roll == roll) return &p->data;
        return nullptr;
    }
    bool remove(const string& roll) {
        int i = hashKey(roll);
        Node* prev = nullptr;
        for (Node* p = table[i]; p; prev = p, p = p->next) {
            if (p->data.roll == roll) {
                if (prev) prev->next = p->next;
                else table[i] = p->next;
                delete p;
                count--;
                return true;
            }
        }
        return false;
    }
    int size() const { return count; }
};
struct AVLNode {
    Student* s;
    AVLNode *left, *right;
    int height;
    AVLNode(Student* st) : s(st), left(nullptr), right(nullptr), height(1) {}
};
class AVLTree {
    AVLNode* root;
    static int height(AVLNode* n) { return n ? n->height : 0; }
    static void update(AVLNode* n) { n->height = 1 + max(height(n->left), height(n->right)); }
    static int balance(AVLNode* n) { return n ? height(n->left) - height(n->right) : 0; }
    static bool less(const Student* a, const Student* b) {
        if (a->gpa != b->gpa) return a->gpa < b->gpa;
        return a->roll < b->roll;
    }
    static AVLNode* rotateRight(AVLNode* y) {
        AVLNode* x = y->left;
        y->left = x->right;
        x->right = y;
        update(y);
        update(x);
        return x;
    }
    static AVLNode* rotateLeft(AVLNode* x) {
        AVLNode* y = x->right;
        x->right = y->left;
        y->left = x;
        update(x);
        update(y);
        return y;
    }
    static AVLNode* rebalance(AVLNode* n) {
        update(n);
        int b = balance(n);
        if (b > 1) {                                 
            if (balance(n->left) < 0) n->left = rotateLeft(n->left);
            return rotateRight(n);
        }
        if (b < -1) {                               
            if (balance(n->right) > 0) n->right = rotateRight(n->right);
            return rotateLeft(n);
        }
        return n;
    }
    static AVLNode* insert(AVLNode* n, Student* s) {
        if (!n) return new AVLNode(s);
        if (less(s, n->s)) n->left = insert(n->left, s);
        else n->right = insert(n->right, s);
        return rebalance(n);
    }
    static AVLNode* minNode(AVLNode* n) {
        while (n->left) n = n->left;
        return n;
    }
    static AVLNode* remove(AVLNode* n, const Student* s) {
        if (!n) return nullptr;
        if (less(s, n->s)) n->left = remove(n->left, s);
        else if (less(n->s, s)) n->right = remove(n->right, s);
        else {
            if (!n->left || !n->right) {
                AVLNode* child = n->left ? n->left : n->right;
                delete n;
                return child;
            }
            AVLNode* m = minNode(n->right);     
            n->s = m->s;
            n->right = remove(n->right, m->s);
        }
        return rebalance(n);
    }
    static void collectDesc(AVLNode* n, vector<Student*>& out, size_t limit) {
        if (!n || out.size() >= limit) return;
        collectDesc(n->right, out, limit);
        if (out.size() < limit) out.push_back(n->s);
        collectDesc(n->left, out, limit);
    }
    static void range(AVLNode* n, double lo, double hi, vector<Student*>& out) {
        if (!n) return;
        if (n->s->gpa <= hi) range(n->right, lo, hi, out);
        if (n->s->gpa >= lo && n->s->gpa <= hi) out.push_back(n->s);
        if (n->s->gpa >= lo) range(n->left, lo, hi, out);
    }
    static void destroy(AVLNode* n) {
        if (!n) return;
        destroy(n->left);
        destroy(n->right);
        delete n;
    }
public:
    AVLTree() : root(nullptr) {}
    ~AVLTree() { destroy(root); }
    void clear() { destroy(root); root = nullptr; }
    void insert(Student* s) { root = insert(root, s); }
    void remove(const Student* s) { root = remove(root, s); }
    int treeHeight() const { return height(root); }
    vector<Student*> top(size_t n) {
        vector<Student*> out;
        collectDesc(root, out, n);
        return out;
    }
    vector<Student*> inRange(double lo, double hi) {
        vector<Student*> out;
        range(root, lo, hi, out);
        return out;
    }
};
// ------- Doubly linked list (history)
enum ActionType { ACT_ADD, ACT_DELETE, ACT_UPDATE };
struct Action {
    ActionType type;
    Student before, after;
    Action *prev, *next;
    Action(ActionType t) : type(t), prev(nullptr), next(nullptr) {}
};
class History {
    Action* head;
    Action* cur;     
    static void freeChain(Action* a) {
        while (a) {
            Action* nx = a->next;
            delete a;
            a = nx;
        }
    }
public:
    History() : head(nullptr), cur(nullptr) {}
    ~History() { freeChain(head); }
    void push(Action* a) {
        Action* stale = cur ? cur->next : head;
        freeChain(stale);
        if (cur) cur->next = nullptr;
        else head = nullptr;
        a->prev = cur;
        if (cur) cur->next = a;
        else head = a;
        cur = a;
    }
    bool canUndo() const { return cur != nullptr; }
    bool canRedo() const { return (cur ? cur->next : head) != nullptr; }
    Action* undo() {
        Action* a = cur;
        cur = cur->prev;
        return a;
    }
    Action* redo() {
        Action* a = cur ? cur->next : head;
        cur = a;
        return a;
    }
};
class Database {
    HashTable hash;
    AVLTree tree;
    History history;
    bool rawAdd(const Student& s) {
        if (!hash.insert(s)) return false;
        tree.insert(hash.search(s.roll));
        return true;
    }
    void rawRemove(const string& roll) {
        Student* p = hash.search(roll);
        if (!p) return;
        tree.remove(p);                    
        hash.remove(roll);
    }
    void rawReplace(const string& roll, const Student& s) {
        rawRemove(roll);
        rawAdd(s);
    }
public:
    int size() const { return hash.size(); }
    int treeHeight() const { return tree.treeHeight(); }
    bool add(const Student& s) {
        if (!rawAdd(s)) return false;
        Action* a = new Action(ACT_ADD);
        a->after = s;
        history.push(a);
        return true;
    }
    Student* find(const string& roll) { return hash.search(roll); }
    bool update(const Student& updated) {
        Student* old = hash.search(updated.roll);
        if (!old) return false;
        Action* a = new Action(ACT_UPDATE);
        a->before = *old;
        a->after = updated;
        rawReplace(updated.roll, updated);
        history.push(a);
        return true;
    }
    bool remove(const string& roll) {
        Student* old = hash.search(roll);
        if (!old) return false;
        Action* a = new Action(ACT_DELETE);
        a->before = *old;
        rawRemove(roll);
        history.push(a);
        return true;
    }
    string undo() {
        if (!history.canUndo()) return "";
        Action* a = history.undo();
        switch (a->type) {
            case ACT_ADD:    rawRemove(a->after.roll); return "Undid: add " + a->after.roll;
            case ACT_DELETE: rawAdd(a->before); return "Undid: delete " + a->before.roll;
            case ACT_UPDATE: rawReplace(a->after.roll, a->before); return "Undid: update " + a->after.roll;
        }
        return "";
    }
    string redo() {
        if (!history.canRedo()) return "";
        Action* a = history.redo();
        switch (a->type) {
            case ACT_ADD:    rawAdd(a->after); return "Redid: add " + a->after.roll;
            case ACT_DELETE: rawRemove(a->before.roll); return "Redid: delete " + a->before.roll;
            case ACT_UPDATE: rawReplace(a->before.roll, a->after); return "Redid: update " + a->before.roll;
        }
        return "";
    }
    vector<Student*> top(size_t n) { return tree.top(n); }
    vector<Student*> inRange(double lo, double hi) { return tree.inRange(lo, hi); }
    // ------------- file handling
    bool save(const string& filename) {
        ofstream out(filename.c_str());
        if (!out) return false;
        vector<Student*> all = tree.top((size_t)hash.size());
        for (size_t i = 0; i < all.size(); i++) {
            const Student* s = all[i];
            out << s->roll << '|' << s->name << '|' << s->dept << '|' << s->gpa << '|';
            for (size_t c = 0; c < s->courses.size(); c++)
                out << (c ? ";" : "") << s->courses[c];
            out << '\n';
        }
        return true;
    }
    int load(const string& filename) {
        ifstream in(filename.c_str());
        if (!in) return 0;
        int loaded = 0;
        string line;
        while (getline(in, line)) {
            if (line.empty()) continue;
            vector<string> f = split(line, '|');
            if (f.size() < 4) continue;
            Student s;
            s.roll = f[0];
            s.name = f[1];
            s.dept = f[2];
            double g = 0.0;
            parseDouble(f[3], g);    
            s.gpa = g;
            if (f.size() > 4 && !f[4].empty())
                s.courses = split(f[4], ';');
            if (rawAdd(s)) loaded++;
        }
        return loaded;
    }
};
// Display
static bool eofReached = false;
static string trim(const string& s) {
    size_t a = s.find_first_not_of(" \t\r\n");
    if (a == string::npos) return "";
    size_t b = s.find_last_not_of(" \t\r\n");
    return s.substr(a, b - a + 1);
}
static string readLine(const string& prompt) {
    cout << prompt;
    string line;
    if (!getline(cin, line)) {
        eofReached = true;
        return "";
    }
    line = trim(line);
    for (size_t i = 0; i < line.size(); i++)
        if (line[i] == '|' || line[i] == ';') line[i] = ' '; 
    return line;
}
static string readRequired(const string& prompt) {
    while (!eofReached) {
        string s = readLine(prompt);
        if (!s.empty()) return s;
        if (!eofReached) cout << "  Value cannot be empty.\n";
    }
    return "";
}

static bool parseGPA(const string& s, double& out) {
    double v = 0.0;
    if (!parseDouble(s, v) || v > 4.0) return false;
    out = v;
    return true;
}
static double readGPA(const string& prompt) {
    while (!eofReached) {
        string s = readLine(prompt);
        double g;
        if (parseGPA(s, g)) return g;
        if (!eofReached) cout << "  GPA must be a number between 0.00 and 4.00.\n";
    }
    return 0.0;
}
static vector<string> splitCourses(const string& line) {
    vector<string> v;
    vector<string> parts = split(line, ',');
    for (size_t i = 0; i < parts.size(); i++) {
        string c = trim(parts[i]);
        if (!c.empty()) v.push_back(c);
    }
    return v;
}
static string joinCourses(const vector<string>& c) {
    string s;
    for (size_t i = 0; i < c.size(); i++) s += (i ? ", " : "") + c[i];
    return s.empty() ? "-" : s;
}
static void printTable(const vector<Student*>& list) {
    if (list.empty()) {
        cout << "  No students found.\n";
        return;
    }
    cout << pad("Rank", 5) << pad("Roll No", 11) << pad("Name", 20)
         << pad("Dept", 8) << pad("GPA", 6) << "Courses\n";
    cout << string(70, '-') << "\n";
    for (size_t i = 0; i < list.size(); i++) {
        const Student* s = list[i];
        cout << pad(to_string(i + 1), 5) << pad(s->roll, 11) << pad(s->name, 20)
             << pad(s->dept, 8) << pad(fmtGPA(s->gpa), 6)
             << joinCourses(s->courses) << "\n";
    }
}
static void printStudent(const Student& s) {
    cout << "  Roll No : " << s.roll << "\n"
         << "  Name    : " << s.name << "\n"
         << "  Dept    : " << s.dept << "\n"
         << "  GPA     : " << fmtGPA(s.gpa) << "\n"
         << "  Courses : " << joinCourses(s.courses) << "\n";
}
static void showMenu() {
    cout << "\n===== STUDENT RECORD DATABASE =====\n"
         << " 1. Add student          2. Search by Roll No\n"
         << " 3. Update student       4. Delete student\n"
         << " 5. Enroll in course     6. Drop a course\n"
         << " 7. List all (by GPA)    8. Top N students\n"
         << " 9. GPA range search    10. Undo\n"
         << "11. Redo                 0. Save and exit\n";
}
static void doAdd(Database& db) {
    Student s;
    s.roll = readRequired("Roll No (e.g. 25K-0925): ");
    if (eofReached) return;
    if (db.find(s.roll)) {
        cout << "  Error: Roll No " << s.roll << " already exists.\n";
        return;
    }
    s.name = readRequired("Name: ");
    s.dept = readRequired("Department: ");
    s.gpa = readGPA("GPA (0.00 - 4.00): ");
    s.courses = splitCourses(readLine("Courses (comma separated, blank for none): "));
    if (eofReached) return;
    db.add(s);
    cout << "  Student " << s.roll << " added.\n";
}
static void doSearch(Database& db) {
    string roll = readRequired("Roll No: ");
    Student* s = db.find(roll);
    if (!s) cout << "  Student not found.\n";
    else printStudent(*s);
}
static void doUpdate(Database& db) {
    string roll = readRequired("Roll No to update: ");
    Student* cur = db.find(roll);
    if (!cur) {
        cout << "  Student not found.\n";
        return;
    }
    Student s = *cur;
    cout << "  (press Enter to keep the current value)\n";
    string v = readLine("Name [" + s.name + "]: ");
    if (!v.empty()) s.name = v;
    v = readLine("Department [" + s.dept + "]: ");
    if (!v.empty()) s.dept = v;
    while (!eofReached) {
        v = readLine("GPA [" + fmtGPA(s.gpa) + "]: ");
        if (v.empty()) break;
        double g;
        if (parseGPA(v, g)) { s.gpa = g; break; }
        cout << "  GPA must be a number between 0.00 and 4.00.\n";
    }
    if (eofReached) return;
    db.update(s);
    cout << "  Student " << roll << " updated.\n";
}
static void doDelete(Database& db) {
    string roll = readRequired("Roll No to delete: ");
    if (db.remove(roll)) cout << "  Student " << roll << " deleted.\n";
    else cout << "  Student not found.\n";
}
static void doCourse(Database& db, bool enroll) {
    string roll = readRequired("Roll No: ");
    Student* cur = db.find(roll);
    if (!cur) {
        cout << "  Student not found.\n";
        return;
    }
    string course = readRequired("Course: ");
    if (eofReached) return;
    Student s = *cur;
    vector<string>::iterator it = find(s.courses.begin(), s.courses.end(), course);
    if (enroll) {
        if (it != s.courses.end()) { cout << "  Already enrolled in " << course << ".\n"; return; }
        s.courses.push_back(course);
    } else {
        if (it == s.courses.end()) { cout << "  Not enrolled in " << course << ".\n"; return; }
        s.courses.erase(it);
    }
    db.update(s);
    cout << (enroll ? "  Enrolled in " : "  Dropped ") << course << ".\n";
}
static int readInt(const string& prompt, int lo, int hi) {
    while (!eofReached) {
        string s = readLine(prompt);
        int v = 0;
        if (parseInt(s, v) && v >= lo && v <= hi) return v;
        if (!eofReached) cout << "  Enter a whole number between " << lo << " and " << hi << ".\n";
    }
    return lo;
}
int main(int argc, char* argv[]) {
    string filename = (argc > 1) ? argv[1] : "students.dat";
    Database db;
    int loaded = db.load(filename);
    if (loaded > 0) cout << "Loaded " << loaded << " record(s) from " << filename << ".\n";
    while (!eofReached) {
        showMenu();
        int choice = readInt("Enter choice: ", 0, 11);
        if (eofReached) break;
        switch (choice) {
            case 1:  doAdd(db); break;
            case 2:  doSearch(db); break;
            case 3:  doUpdate(db); break;
            case 4:  doDelete(db); break;
            case 5:  doCourse(db, true); break;
            case 6:  doCourse(db, false); break;
            case 7:  printTable(db.top((size_t)db.size())); break;
            case 8: {
                int n = readInt("How many students: ", 1, 1000);
                printTable(db.top((size_t)n));
                break;
            }
            case 9: {
                double lo = readGPA("Minimum GPA: ");
                double hi = readGPA("Maximum GPA: ");
                if (lo > hi) swap(lo, hi);
                printTable(db.inRange(lo, hi));
                break;
            }
            case 10: {
                string m = db.undo();
                cout << "  " << (m.empty() ? "Nothing to undo." : m) << "\n";
                break;
            }
            case 11: {
                string m = db.redo();
                cout << "  " << (m.empty() ? "Nothing to redo." : m) << "\n";
                break;
            }
            case 0:
                eofReached = true;
                break;
        }
    }
    if (db.save(filename))
        cout << "\n" << db.size() << " record(s) saved to " << filename << ". Goodbye.\n";
    else
        cout << "\nError: could not write " << filename << ".\n";
    return 0;
}