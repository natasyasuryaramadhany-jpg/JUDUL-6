// expense_tracker.cpp
// Expense Tracker sederhana menggunakan Hash Table (Separate Chaining).
// Kompilasi: g++ -std=c++17 -O2 expense_tracker.cpp -o expense_tracker

#include <bits/stdc++.h>
using namespace std;

// ---------------- Hash table (Separate Chaining) untuk key = string, value = double ----------------
const int TABLE_SIZE = 101; // pilih bilangan prima kecil untuk distribusi lebih baik

struct CatNode {
    string key;      // kategori (contoh: "Makanan", "Transport", ...)
    double value;    // total nominal untuk kategori
    CatNode* next;
    CatNode(const string &k, double v) : key(k), value(v), next(nullptr) {}
};

class CategoryHashMap {
private:
    vector<CatNode*> table;

    // Simple polynomial rolling hash for strings
    int hashFn(const string &s) const {
        unsigned long long h = 0;
        const unsigned long long p = 1315423911ULL; // konstanta besar
        for (char c : s) {
            h = h * 1315423911ULL + (unsigned char)c + 7;
        }
        return (int)(h % TABLE_SIZE);
    }

public:
    CategoryHashMap() : table(TABLE_SIZE, nullptr) {}

    // Insert or add amount to existing key
    void addAmount(const string &key, double amount) {
        int idx = hashFn(key);
        CatNode* cur = table[idx];
        while (cur) {
            if (cur->key == key) {
                cur->value += amount;
                return;
            }
            cur = cur->next;
        }
        // not found -> create new head
        CatNode* node = new CatNode(key, amount);
        node->next = table[idx];
        table[idx] = node;
    }

    // Get value for a key; returns 0 if not found
    double getValue(const string &key) const {
        int idx = hashFn(key);
        CatNode* cur = table[idx];
        while (cur) {
            if (cur->key == key) return cur->value;
            cur = cur->next;
        }
        return 0.0;
    }

    // Display all categories and totals
    void displayAll() const {
        cout << "\nTotal Per Kategori:\n";
        bool any = false;
        for (int i = 0; i < TABLE_SIZE; ++i) {
            CatNode* cur = table[i];
            while (cur) {
                cout << " - " << cur->key << " : " << fixed << setprecision(2) << cur->value << '\n';
                any = true;
                cur = cur->next;
            }
        }
        if (!any) cout << " (Belum ada kategori / transaksi)\n";
    }

    // Clear memory
    ~CategoryHashMap() {
        for (int i = 0; i < TABLE_SIZE; ++i) {
            CatNode* cur = table[i];
            while (cur) {
                CatNode* nxt = cur->next;
                delete cur;
                cur = nxt;
            }
            table[i] = nullptr;
        }
    }
};

// ---------------- Transaction storage and utilities ----------------
struct Transaction {
    string date;    // format "YYYY-MM-DD"
    string category;
    double amount;
    Transaction(const string &d, const string &c, double a) : date(d), category(c), amount(a) {}
};

// helper: parse YYYY-MM-DD into ints (year, month, day)
bool parseDate(const string &s, int &year, int &month, int &day) {
    if (s.size() != 10 || s[4] != '-' || s[7] != '-') return false;
    try {
        year = stoi(s.substr(0,4));
        month = stoi(s.substr(5,2));
        day = stoi(s.substr(8,2));
    } catch(...) { return false; }
    if (month < 1 || month > 12 || day < 1 || day > 31) return false; // sederhana
    return true;
}

// compute daily total: sum transactions matching exact date
double computeDailyTotal(const vector<Transaction> &list, const string &date) {
    double sum = 0.0;
    for (const auto &t : list) if (t.date == date) sum += t.amount;
    return sum;
}

// compute monthly total: sum transactions with same year and month
double computeMonthlyTotal(const vector<Transaction> &list, int year, int month) {
    double sum = 0.0;
    for (const auto &t : list) {
        int y, m, d;
        if (parseDate(t.date, y, m, d)) {
            if (y == year && m == month) sum += t.amount;
        }
    }
    return sum;
}

// ---------------- Main program (CLI) ----------------
void printMenu() {
    cout << "\n=== Expense Tracker (Separate Chaining HashMap) ===\n";
    cout << "1. Tambah transaksi\n";
    cout << "2. Tampilkan total per kategori\n";
    cout << "3. Tampilkan total pada tanggal (YYYY-MM-DD)\n";
    cout << "4. Tampilkan total pada bulan (YYYY-MM)\n";
    cout << "5. Daftar semua transaksi\n";
    cout << "6. Keluar\n";
    cout << "Pilih (1-6): ";
}

int main() {
    CategoryHashMap cmap;
    vector<Transaction> transactions;
    int choice;

    while (true) {
        printMenu();
        if (!(cin >> choice)) { // input tidak valid
            cin.clear();
            string skip; getline(cin, skip);
            cout << "Input tidak valid. Coba lagi.\n";
            continue;
        }
        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        if (choice == 1) {
            string date, category;
            double amount;
            cout << "Masukkan tanggal (YYYY-MM-DD): ";
            getline(cin, date);
            int y,m,d;
            if (!parseDate(date, y, m, d)) {
                cout << "Format tanggal salah. Gunakan YYYY-MM-DD.\n";
                continue;
            }
            cout << "Masukkan kategori (contoh: Makanan, Transport): ";
            getline(cin, category);
            if (category.empty()) category = "Uncategorized";
            cout << "Masukkan jumlah (angka, tanpa pemisah): ";
            if (!(cin >> amount)) {
                cin.clear();
                string skip; getline(cin, skip);
                cout << "Input jumlah tidak valid.\n";
                continue;
            }
            cin.ignore(numeric_limits<streamsize>::max(), '\n');

            // simpan transaksi
            transactions.emplace_back(date, category, amount);
            // update category total di hash map
            cmap.addAmount(category, amount);

            cout << "Transaksi berhasil ditambahkan.\n";

        } else if (choice == 2) {
            cmap.displayAll();

        } else if (choice == 3) {
            string date;
            cout << "Masukkan tanggal (YYYY-MM-DD): ";
            getline(cin, date);
            int y,m,d;
            if (!parseDate(date, y, m, d)) {
                cout << "Format tanggal salah.\n";
                continue;
            }
            double total = computeDailyTotal(transactions, date);
            cout << "Total pengeluaran pada " << date << " = " << fixed << setprecision(2) << total << "\n";

        } else if (choice == 4) {
            string ym;
            cout << "Masukkan bulan (YYYY-MM): ";
            getline(cin, ym);
            if (ym.size() != 7 || ym[4] != '-') {
                cout << "Format salah. Gunakan YYYY-MM.\n";
                continue;
            }
            int year = stoi(ym.substr(0,4));
            int month = stoi(ym.substr(5,2));
            double total = computeMonthlyTotal(transactions, year, month);
            cout << "Total pengeluaran pada " << ym << " = " << fixed << setprecision(2) << total << "\n";

        } else if (choice == 5) {
            cout << "\nDaftar Transaksi (terbaru terakhir):\n";
            if (transactions.empty()) {
                cout << " (Belum ada transaksi)\n";
            } else {
                int idx = 1;
                for (const auto &t : transactions) {
                    cout << idx++ << ". " << t.date << " | " << t.category << " | " << fixed << setprecision(2) << t.amount << "\n";
                }
            }

        } else if (choice == 6) {
            cout << "Keluar. Terima kasih.\n";
            break;

        } else {
            cout << "Pilihan tidak tersedia. Masukkan angka 1-6.\n";
        }
    }

    return 0;
}
