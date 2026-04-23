
#include <iostream>
#include <string>
#include <vector>
#include <fstream>
#include <sstream>
#include <stack>
#include <map>
#include <iomanip>
#include <algorithm>
#include <cstring>

using namespace std;

// Constants
const int MAX_USER_ID_LENGTH = 30;
const int MAX_PASSWORD_LENGTH = 30;
const int MAX_USERNAME_LENGTH = 30;
const int MAX_ISBN_LENGTH = 20;
const int MAX_BOOK_NAME_LENGTH = 60;
const int MAX_AUTHOR_LENGTH = 60;
const int MAX_KEYWORD_LENGTH = 60;
const int MAX_QUANTITY_LENGTH = 10;
const int MAX_PRICE_LENGTH = 13;

// Account structure
struct Account {
    char user_id[MAX_USER_ID_LENGTH + 1];
    char password[MAX_PASSWORD_LENGTH + 1];
    char username[MAX_USERNAME_LENGTH + 1];
    int privilege;
    
    Account() {
        memset(user_id, 0, sizeof(user_id));
        memset(password, 0, sizeof(password));
        memset(username, 0, sizeof(username));
        privilege = 0;
    }
    
    Account(const string& uid, const string& pwd, const string& uname, int priv) {
        strncpy(user_id, uid.c_str(), MAX_USER_ID_LENGTH);
        strncpy(password, pwd.c_str(), MAX_PASSWORD_LENGTH);
        strncpy(username, uname.c_str(), MAX_USERNAME_LENGTH);
        privilege = priv;
    }
};

// Book structure
struct Book {
    char isbn[MAX_ISBN_LENGTH + 1];
    char book_name[MAX_BOOK_NAME_LENGTH + 1];
    char author[MAX_AUTHOR_LENGTH + 1];
    char keyword[MAX_KEYWORD_LENGTH + 1];
    double price;
    int quantity;
    
    Book() {
        memset(isbn, 0, sizeof(isbn));
        memset(book_name, 0, sizeof(book_name));
        memset(author, 0, sizeof(author));
        memset(keyword, 0, sizeof(keyword));
        price = 0.0;
        quantity = 0;
    }
    
    Book(const string& isbn_str) {
        memset(isbn, 0, sizeof(isbn));
        memset(book_name, 0, sizeof(book_name));
        memset(author, 0, sizeof(author));
        memset(keyword, 0, sizeof(keyword));
        strncpy(isbn, isbn_str.c_str(), MAX_ISBN_LENGTH);
        price = 0.0;
        quantity = 0;
    }
};

// Finance record structure
struct FinanceRecord {
    double income;
    double expense;
    
    FinanceRecord() : income(0.0), expense(0.0) {}
    FinanceRecord(double inc, double exp) : income(inc), expense(exp) {}
};

// Account Manager
class AccountManager {
private:
    string account_file = "accounts.dat";
    map<string, Account> accounts;
    stack<string> login_stack;
    string current_user;
    int current_privilege;
    
public:
    AccountManager() : current_privilege(0) {
        load_accounts();
        // Initialize root account if not exists
        if (accounts.find("root") == accounts.end()) {
            Account root_account("root", "sjtu", "root", 7);
            accounts["root"] = root_account;
            save_accounts();
        }
    }
    
    void load_accounts() {
        ifstream file(account_file, ios::binary);
        if (!file.is_open()) return;
        
        Account acc;
        while (file.read(reinterpret_cast<char*>(&acc), sizeof(Account))) {
            accounts[string(acc.user_id)] = acc;
        }
        file.close();
    }
    
    void save_accounts() {
        ofstream file(account_file, ios::binary);
        if (!file.is_open()) return;
        
        for (const auto& pair : accounts) {
            file.write(reinterpret_cast<const char*>(&pair.second), sizeof(Account));
        }
        file.close();
    }
    
    bool validate_user_id(const string& user_id) {
        if (user_id.empty() || user_id.length() > MAX_USER_ID_LENGTH) return false;
        for (char c : user_id) {
            if (!isalnum(c) && c != '_') return false;
        }
        return true;
    }
    
    bool validate_password(const string& password) {
        if (password.empty() || password.length() > MAX_PASSWORD_LENGTH) return false;
        for (char c : password) {
            if (!isalnum(c) && c != '_') return false;
        }
        return true;
    }
    
    bool validate_username(const string& username) {
        if (username.empty() || username.length() > MAX_USERNAME_LENGTH) return false;
        for (char c : username) {
            if (iscntrl(c)) return false;
        }
        return true;
    }
    
    bool su(const string& user_id, const string& password = "") {
        if (accounts.find(user_id) == accounts.end()) return false;
        
        Account& acc = accounts[user_id];
        
        // Check password
        if (current_privilege <= acc.privilege) {
            if (password != acc.password) return false;
        }
        
        login_stack.push(current_user);
        current_user = user_id;
        current_privilege = acc.privilege;
        return true;
    }
    
    bool logout() {
        if (login_stack.empty()) return false;
        
        current_user = login_stack.top();
        login_stack.pop();
        
        if (current_user.empty()) {
            current_privilege = 0;
        } else {
            current_privilege = accounts[current_user].privilege;
        }
        return true;
    }
    
    bool register_account(const string& user_id, const string& password, const string& username) {
        if (!validate_user_id(user_id) || !validate_password(password) || !validate_username(username)) {
            return false;
        }
        
        if (accounts.find(user_id) != accounts.end()) return false;
        
        Account new_acc(user_id, password, username, 1);
        accounts[user_id] = new_acc;
        save_accounts();
        return true;
    }
    
    bool passwd(const string& user_id, const string& new_password, const string& current_password = "") {
        if (accounts.find(user_id) == accounts.end()) return false;
        if (!validate_password(new_password)) return false;
        
        Account& acc = accounts[user_id];
        
        // Check current password if not root
        if (current_privilege != 7) {
            if (current_password != acc.password) return false;
        }
        
        strncpy(acc.password, new_password.c_str(), MAX_PASSWORD_LENGTH);
        save_accounts();
        return true;
    }
    
    bool useradd(const string& user_id, const string& password, int privilege, const string& username) {
        if (privilege >= current_privilege) return false;
        if (privilege != 1 && privilege != 3) return false;
        if (!validate_user_id(user_id) || !validate_password(password) || !validate_username(username)) {
            return false;
        }
        
        if (accounts.find(user_id) != accounts.end()) return false;
        
        Account new_acc(user_id, password, username, privilege);
        accounts[user_id] = new_acc;
        save_accounts();
        return true;
    }
    
    bool delete_account(const string& user_id) {
        if (accounts.find(user_id) == accounts.end()) return false;
        
        // Check if user is logged in
        stack<string> temp = login_stack;
        while (!temp.empty()) {
            if (temp.top() == user_id) return false;
            temp.pop();
        }
        if (current_user == user_id) return false;
        
        accounts.erase(user_id);
        save_accounts();
        return true;
    }
    
    int get_current_privilege() const { return current_privilege; }
    string get_current_user() const { return current_user; }
};

// Book Manager
class BookManager {
private:
    string book_file = "books.dat";
    map<string, Book> books;
    string selected_isbn;
    
public:
    BookManager() {
        load_books();
    }
    
    void load_books() {
        ifstream file(book_file, ios::binary);
        if (!file.is_open()) return;
        
        Book book;
        while (file.read(reinterpret_cast<char*>(&book), sizeof(Book))) {
            books[string(book.isbn)] = book;
        }
        file.close();
    }
    
    void save_books() {
        ofstream file(book_file, ios::binary);
        if (!file.is_open()) return;
        
        for (const auto& pair : books) {
            file.write(reinterpret_cast<const char*>(&pair.second), sizeof(Book));
        }
        file.close();
    }
    
    bool validate_isbn(const string& isbn) {
        if (isbn.empty() || isbn.length() > MAX_ISBN_LENGTH) return false;
        for (char c : isbn) {
            if (iscntrl(c)) return false;
        }
        return true;
    }
    
    bool validate_book_name(const string& name) {
        if (name.empty() || name.length() > MAX_BOOK_NAME_LENGTH) return false;
        for (char c : name) {
            if (iscntrl(c) || c == '"') return false;
        }
        return true;
    }
    
    bool validate_author(const string& author) {
        if (author.empty() || author.length() > MAX_AUTHOR_LENGTH) return false;
        for (char c : author) {
            if (iscntrl(c) || c == '"') return false;
        }
        return true;
    }
    
    bool validate_keyword(const string& keyword) {
        if (keyword.empty() || keyword.length() > MAX_KEYWORD_LENGTH) return false;
        for (char c : keyword) {
            if (iscntrl(c) || c == '"') return false;
        }
        return true;
    }
    
    void select(const string& isbn) {
        if (!validate_isbn(isbn)) return;
        
        if (books.find(isbn) == books.end()) {
            books[isbn] = Book(isbn);
            save_books();
        }
        selected_isbn = isbn;
    }
    
    string get_selected_isbn() const { return selected_isbn; }
    
    vector<Book> show_books(const string& isbn = "", const string& name = "", 
                           const string& author = "", const string& keyword = "") {
        vector<Book> result;
        
        for (const auto& pair : books) {
            const Book& book = pair.second;
            bool match = true;
            
            if (!isbn.empty() && string(book.isbn) != isbn) match = false;
            if (!name.empty() && string(book.book_name) != name) match = false;
            if (!author.empty() && string(book.author) != author) match = false;
            if (!keyword.empty() && string(book.keyword) != keyword) match = false;
            
            if (match) {
                result.push_back(book);
            }
        }
        
        return result;
    }
    
    bool modify_book(const string& isbn, const string& name, const string& author, 
                    const string& keyword, double price) {
        if (selected_isbn.empty()) return false;
        if (books.find(selected_isbn) == books.end()) return false;
        
        Book& book = books[selected_isbn];
        
        if (!isbn.empty()) {
            if (!validate_isbn(isbn)) return false;
            if (isbn != selected_isbn && books.find(isbn) != books.end()) return false;
            
            books.erase(selected_isbn);
            strncpy(book.isbn, isbn.c_str(), MAX_ISBN_LENGTH);
            books[isbn] = book;
            selected_isbn = isbn;
        }
        
        if (!name.empty()) {
            if (!validate_book_name(name)) return false;
            strncpy(book.book_name, name.c_str(), MAX_BOOK_NAME_LENGTH);
        }
        
        if (!author.empty()) {
            if (!validate_author(author)) return false;
            strncpy(book.author, author.c_str(), MAX_AUTHOR_LENGTH);
        }
        
        if (!keyword.empty()) {
            if (!validate_keyword(keyword)) return false;
            strncpy(book.keyword, keyword.c_str(), MAX_KEYWORD_LENGTH);
        }
        
        if (price >= 0) {
            book.price = price;
        }
        
        save_books();
        return true;
    }
    
    bool buy_book(const string& isbn, int quantity, double& total_cost) {
        if (books.find(isbn) == books.end()) return false;
        if (quantity <= 0) return false;
        
        Book& book = books[isbn];
        if (book.quantity < quantity) return false;
        
        book.quantity -= quantity;
        total_cost = book.price * quantity;
        save_books();
        return true;
    }
    
    bool import_books(int quantity, double total_cost) {
        if (selected_isbn.empty()) return false;
        if (quantity <= 0 || total_cost <= 0) return false;
        if (books.find(selected_isbn) == books.end()) return false;
        
        Book& book = books[selected_isbn];
        book.quantity += quantity;
        save_books();
        return true;
    }
};

// Log Manager
class LogManager {
private:
    string finance_file = "finance.dat";
    vector<FinanceRecord> finance_records;
    
public:
    LogManager() {
        load_finance();
    }
    
    void load_finance() {
        ifstream file(finance_file, ios::binary);
        if (!file.is_open()) return;
        
        FinanceRecord record;
        while (file.read(reinterpret_cast<char*>(&record), sizeof(FinanceRecord))) {
            finance_records.push_back(record);
        }
        file.close();
    }
    
    void save_finance() {
        ofstream file(finance_file, ios::binary);
        if (!file.is_open()) return;
        
        for (const auto& record : finance_records) {
            file.write(reinterpret_cast<const char*>(&record), sizeof(FinanceRecord));
        }
        file.close();
    }
    
    void add_income(double amount) {
        finance_records.push_back(FinanceRecord(amount, 0.0));
        save_finance();
    }
    
    void add_expense(double amount) {
        finance_records.push_back(FinanceRecord(0.0, amount));
        save_finance();
    }
    
    pair<double, double> get_finance_summary(int count = -1) {
        double total_income = 0.0;
        double total_expense = 0.0;
        
        int start = (count == -1 || count >= finance_records.size()) ? 0 : finance_records.size() - count;
        
        for (int i = start; i < finance_records.size(); i++) {
            total_income += finance_records[i].income;
            total_expense += finance_records[i].expense;
        }
        
        return make_pair(total_income, total_expense);
    }
};

// Command Parser
class CommandParser {
private:
    AccountManager account_mgr;
    BookManager book_mgr;
    LogManager log_mgr;
    
public:
    void parse_and_execute(const string& command_line) {
        istringstream iss(command_line);
        vector<string> tokens;
        string token;
        
        while (iss >> token) {
            tokens.push_back(token);
        }
        
        if (tokens.empty()) return;
        
        string cmd = tokens[0];
        
        if (cmd == "quit" || cmd == "exit") {
            exit(0);
        }
        else if (cmd == "su") {
            if (tokens.size() == 2) {
                if (!account_mgr.su(tokens[1])) {
                    cout << "Invalid" << endl;
                }
            } else if (tokens.size() == 3) {
                if (!account_mgr.su(tokens[1], tokens[2])) {
                    cout << "Invalid" << endl;
                }
            } else {
                cout << "Invalid" << endl;
            }
        }
        else if (cmd == "logout") {
            if (account_mgr.get_current_privilege() < 1 || !account_mgr.logout()) {
                cout << "Invalid" << endl;
            }
        }
        else if (cmd == "register") {
            if (tokens.size() == 4) {
                if (!account_mgr.register_account(tokens[1], tokens[2], tokens[3])) {
                    cout << "Invalid" << endl;
                }
            } else {
                cout << "Invalid" << endl;
            }
        }
        else if (cmd == "passwd") {
            if (tokens.size() == 3) {
                if (account_mgr.get_current_privilege() < 1 || 
                    !account_mgr.passwd(tokens[1], tokens[2])) {
                    cout << "Invalid" << endl;
                }
            } else if (tokens.size() == 4) {
                if (account_mgr.get_current_privilege() < 1 || 
                    !account_mgr.passwd(tokens[1], tokens[3], tokens[2])) {
                    cout << "Invalid" << endl;
                }
            } else {
                cout << "Invalid" << endl;
            }
        }
        else if (cmd == "useradd") {
            if (tokens.size() == 5) {
                if (account_mgr.get_current_privilege() < 3 || 
                    !account_mgr.useradd(tokens[1], tokens[2], stoi(tokens[3]), tokens[4])) {
                    cout << "Invalid" << endl;
                }
            } else {
                cout << "Invalid" << endl;
            }
        }
        else if (cmd == "delete") {
            if (tokens.size() == 2) {
                if (account_mgr.get_current_privilege() < 7 || 
                    !account_mgr.delete_account(tokens[1])) {
                    cout << "Invalid" << endl;
                }
            } else {
                cout << "Invalid" << endl;
            }
        }
        else if (cmd == "show") {
            if (account_mgr.get_current_privilege() < 1) {
                cout << "Invalid" << endl;
                return;
            }
            
            if (tokens.size() == 1) {
                vector<Book> books = book_mgr.show_books();
                for (const auto& book : books) {
                    cout << book.isbn << "\t" << book.book_name << "\t" 
                         << book.author << "\t" << book.keyword << "\t"
                         << fixed << setprecision(2) << book.price << "\t" 
                         << book.quantity << endl;
                }
            } else {
                // Parse show with parameters
                string isbn, name, author, keyword;
                for (int i = 1; i < tokens.size(); i++) {
                    if (tokens[i].substr(0, 6) == "-ISBN=") {
                        isbn = tokens[i].substr(6);
                    } else if (tokens[i].substr(0, 7) == "-name=") {
                        name = tokens[i].substr(7, tokens[i].length() - 8); // Remove quotes
                    } else if (tokens[i].substr(0, 9) == "-author=") {
                        author = tokens[i].substr(9, tokens[i].length() - 10); // Remove quotes
                    } else if (tokens[i].substr(0, 10) == "-keyword=") {
                        keyword = tokens[i].substr(10, tokens[i].length() - 11); // Remove quotes
                    }
                }
                
                vector<Book> books = book_mgr.show_books(isbn, name, author, keyword);
                for (const auto& book : books) {
                    cout << book.isbn << "\t" << book.book_name << "\t" 
                         << book.author << "\t" << book.keyword << "\t"
                         << fixed << setprecision(2) << book.price << "\t" 
                         << book.quantity << endl;
                }
            }
        }
        else if (cmd == "buy") {
            if (tokens.size() == 3) {
                if (account_mgr.get_current_privilege() < 1) {
                    cout << "Invalid" << endl;
                    return;
                }
                
                double total_cost;
                if (book_mgr.buy_book(tokens[1], stoi(tokens[2]), total_cost)) {
                    cout << fixed << setprecision(2) << total_cost << endl;
                    log_mgr.add_income(total_cost);
                } else {
                    cout << "Invalid" << endl;
                }
            } else {
                cout << "Invalid" << endl;
            }
        }
        else if (cmd == "select") {
            if (tokens.size() == 2) {
                if (account_mgr.get_current_privilege() < 3) {
                    cout << "Invalid" << endl;
                    return;
                }
                book_mgr.select(tokens[1]);
            } else {
                cout << "Invalid" << endl;
            }
        }
        else if (cmd == "modify") {
            if (account_mgr.get_current_privilege() < 3) {
                cout << "Invalid" << endl;
                return;
            }
            
            string isbn, name, author, keyword;
            double price = -1.0;
            
            for (int i = 1; i < tokens.size(); i++) {
                if (tokens[i].substr(0, 6) == "-ISBN=") {
                    isbn = tokens[i].substr(6);
                } else if (tokens[i].substr(0, 7) == "-name=") {
                    name = tokens[i].substr(7, tokens[i].length() - 8); // Remove quotes
                } else if (tokens[i].substr(0, 9) == "-author=") {
                    author = tokens[i].substr(9, tokens[i].length() - 10); // Remove quotes
                } else if (tokens[i].substr(0, 10) == "-keyword=") {
                    keyword = tokens[i].substr(10, tokens[i].length() - 11); // Remove quotes
                } else if (tokens[i].substr(0, 7) == "-price=") {
                    price = stod(tokens[i].substr(7));
                }
            }
            
            if (!book_mgr.modify_book(isbn, name, author, keyword, price)) {
                cout << "Invalid" << endl;
            }
        }
        else if (cmd == "import") {
            if (tokens.size() == 3) {
                if (account_mgr.get_current_privilege() < 3) {
                    cout << "Invalid" << endl;
                    return;
                }
                
                if (book_mgr.import_books(stoi(tokens[1]), stod(tokens[2]))) {
                    log_mgr.add_expense(stod(tokens[2]));
                } else {
                    cout << "Invalid" << endl;
                }
            } else {
                cout << "Invalid" << endl;
            }
        }
        else if (cmd == "show" && tokens.size() > 1 && tokens[1] == "finance") {
            if (account_mgr.get_current_privilege() < 7) {
                cout << "Invalid" << endl;
                return;
            }
            
            int count = -1;
            if (tokens.size() == 3) {
                count = stoi(tokens[2]);
            }
            
            auto summary = log_mgr.get_finance_summary(count);
            cout << "+ " << fixed << setprecision(2) << summary.first 
                 << " - " << fixed << setprecision(2) << summary.second << endl;
        }
        else if (cmd == "log") {
            if (account_mgr.get_current_privilege() < 7) {
                cout << "Invalid" << endl;
            }
        }
        else if (cmd == "report") {
            if (tokens.size() == 2) {
                if (account_mgr.get_current_privilege() < 7) {
                    cout << "Invalid" << endl;
                }
            }
        }
        else {
            cout << "Invalid" << endl;
        }
    }
};

int main() {
    CommandParser parser;
    string command_line;
    
    while (getline(cin, command_line)) {
        parser.parse_and_execute(command_line);
    }
    
    return 0;
}
