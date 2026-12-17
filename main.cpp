
#include <iostream>
#include <iomanip>
#include <vector>
#include <string>
#include <cctype>

using namespace std;

class Person {
protected:
    int id;
    string name;

public:
    Person() : id(0), name("") {}
    Person(int id, string name) : id(id), name(name) {}
    Person(const Person& other) : id(other.id), name(other.name) {}
    virtual ~Person() {}

    int getId() const { return id; }
    string getName() const { return name; }

    void setId(int id) { this->id = id; }
    void setName(string name) { this->name = name; }

    virtual void displayRoleInfo() const = 0;
};

class Student : public Person {
private:
    string department;
    int issuedBooksCount;
    static int totalStudents;

public:
    Student() : Person(), department(""), issuedBooksCount(0) {
        totalStudents++;
    }

    Student(int id, string name, string department)
        : Person(id, name), department(department), issuedBooksCount(0) {
        totalStudents++;
    }

    Student(const Student& other)
        : Person(other), department(other.department), issuedBooksCount(other.issuedBooksCount) {
        totalStudents++;
    }

    ~Student() {}

    string getDepartment() const { return department; }
    int getIssuedBooksCount() const { return issuedBooksCount; }

    void setDepartment(string department) { this->department = department; }
    void incrementIssuedBooks() { issuedBooksCount++; }
    void decrementIssuedBooks() {
        if (issuedBooksCount > 0) issuedBooksCount--;
    }

    static int getTotalStudents() {
        return totalStudents;
    }

    void displayRoleInfo() const override {
        cout << "| " << left << setw(10) << id
             << "| " << left << setw(24) << name
             << "| " << left << setw(24) << department
             << "| " << left << setw(13) << issuedBooksCount << "|" << endl;
    }
};

int Student::totalStudents = 0;

class Librarian : public Person {
private:
    string employeeCode;

public:
    Librarian() : Person(), employeeCode("") {}

    Librarian(int id, string name, string employeeCode)
        : Person(id, name), employeeCode(employeeCode) {}

    Librarian(const Librarian& other)
        : Person(other), employeeCode(other.employeeCode) {}

    ~Librarian() {}

    string getEmployeeCode() const { return employeeCode; }
    void setEmployeeCode(string employeeCode) { this->employeeCode = employeeCode; }

    void displayRoleInfo() const override {
        cout << "Librarian ID: " << id
             << " | Name: " << name
             << " | Employee Code: " << employeeCode << endl;
    }
};

class Book {
private:
    int bookId;
    string title;
    string author;
    bool isAvailable;
    int issuedToStudentId;
    static int totalBooks;

public:
    Book() : bookId(0), title(""), author(""), isAvailable(true), issuedToStudentId(-1) {
        totalBooks++;
    }

    Book(int bookId, string title, string author)
        : bookId(bookId), title(title), author(author), isAvailable(true), issuedToStudentId(-1) {
        totalBooks++;
    }

    Book(const Book& other)
        : bookId(other.bookId), title(other.title), author(other.author),
          isAvailable(other.isAvailable), issuedToStudentId(other.issuedToStudentId) {
        totalBooks++;
    }

    ~Book() {}

    int getBookId() const { return bookId; }
    string getTitle() const { return title; }
    string getAuthor() const { return author; }
    bool getAvailability() const { return isAvailable; }
    int getIssuedToStudentId() const { return issuedToStudentId; }

    void setBookId(int bookId) { this->bookId = bookId; }
    void setTitle(string title) { this->title = title; }
    void setAuthor(string author) { this->author = author; }

    void issueBook(int studentId) {
        isAvailable = false;
        issuedToStudentId = studentId;
    }

    void returnBook() {
        isAvailable = true;
        issuedToStudentId = -1;
    }

    static int getTotalBooks() {
        return totalBooks;
    }

    void displayBook() const {
        string statusText = isAvailable ? "Available" : "Issued (ID: " + to_string(issuedToStudentId) + ")";
        cout << "| " << left << setw(8) << bookId
             << "| " << left << setw(46) << title
             << "| " << left << setw(24) << author
             << "| " << left << setw(22) << statusText << "|" << endl;
    }
};

int Book::totalBooks = 0;

string toLowerText(const string& str) {
    string result = str;
    for (size_t i = 0; i < result.size(); i++) {
        result[i] = static_cast<char>(tolower(static_cast<unsigned char>(result[i])));
    }
    return result;
}

class Library {
private:
    string libraryName;
    Librarian headLibrarian;
    vector<Book> books;
    vector<Student*> students;

    void loadInitialBooks() {
        books.push_back(Book(1001, "The C++ Programming Language", "Bjarne Stroustrup"));
        books.push_back(Book(1002, "Effective Modern C++", "Scott Meyers"));
        books.push_back(Book(1003, "Clean Code", "Robert C. Martin"));
        books.push_back(Book(1004, "Design Patterns", "Erich Gamma"));
        books.push_back(Book(1005, "Introduction to Algorithms", "Thomas H. Cormen"));
        books.push_back(Book(1006, "Operating System Concepts", "Abraham Silberschatz"));
        books.push_back(Book(1007, "Computer Networking", "James F. Kurose"));
        books.push_back(Book(1008, "Database System Concepts", "Henry F. Korth"));
        books.push_back(Book(1009, "Artificial Intelligence: A Modern Approach", "Stuart Russell"));
        books.push_back(Book(1010, "The Pragmatic Programmer", "Andrew Hunt"));
        books.push_back(Book(1011, "Structure & Interpretation of Programs", "Harold Abelson"));
        books.push_back(Book(1012, "Computer Organization and Design", "David A. Patterson"));
        books.push_back(Book(1013, "Compilers: Principles & Techniques", "Alfred V. Aho"));
        books.push_back(Book(1014, "Discrete Mathematics & Applications", "Kenneth H. Rosen"));
        books.push_back(Book(1015, "Data Structures & Algorithm Analysis", "Mark Allen Weiss"));
        books.push_back(Book(1016, "Head First Object-Oriented Analysis", "Brett D. McLaughlin"));
        books.push_back(Book(1017, "Code Complete", "Steve McConnell"));
        books.push_back(Book(1018, "Refactoring", "Martin Fowler"));
    }

    void loadInitialStudents() {
        students.push_back(new Student(2001, "Ali Raza", "Computer Science"));
        students.push_back(new Student(2002, "Ayesha Khan", "Software Engineering"));
        students.push_back(new Student(2003, "Usman Tariq", "Information Technology"));
        students.push_back(new Student(2004, "Fatima Noor", "Data Science"));
        students.push_back(new Student(2005, "Bilal Ahmed", "Computer Science"));
        students.push_back(new Student(2006, "Zainab Malik", "Artificial Intelligence"));
        students.push_back(new Student(2007, "Hamza Sheikh", "Cyber Security"));
        students.push_back(new Student(2008, "Sara Mahmood", "Software Engineering"));
        students.push_back(new Student(2009, "Daniyal Iqbal", "Computer Engineering"));
        students.push_back(new Student(2010, "Hina Siddiqui", "Data Science"));
        students.push_back(new Student(2011, "Omer Farooq", "Information Technology"));
        students.push_back(new Student(2012, "Maryam Javed", "Computer Science"));
    }

    void printBookTableHeader() const {
        cout << "+---------+-----------------------------------------------+-------------------------+-----------------------+" << endl;
        cout << "| " << left << setw(8) << "Book ID"
             << "| " << left << setw(46) << "Title"
             << "| " << left << setw(24) << "Author"
             << "| " << left << setw(22) << "Status" << "|" << endl;
        cout << "+---------+-----------------------------------------------+-------------------------+-----------------------+" << endl;
    }

    void printBookTableFooter() const {
        cout << "+---------+-----------------------------------------------+-------------------------+-----------------------+" << endl;
    }

    void printStudentTableHeader() const {
        cout << "+-----------+-------------------------+-------------------------+--------------+" << endl;
        cout << "| " << left << setw(10) << "Student ID"
             << "| " << left << setw(24) << "Full Name"
             << "| " << left << setw(24) << "Department"
             << "| " << left << setw(13) << "Issued Books" << "|" << endl;
        cout << "+-----------+-------------------------+-------------------------+--------------+" << endl;
    }

    void printStudentTableFooter() const {
        cout << "+-----------+-------------------------+-------------------------+--------------+" << endl;
    }

public:
    Library(string name, Librarian librarian)
        : libraryName(name), headLibrarian(librarian) {
        loadInitialBooks();
        loadInitialStudents();
    }

    ~Library() {
        for (size_t i = 0; i < students.size(); i++) {
            delete students[i];
        }
        students.clear();
    }

    void displayLibraryInfo() const {
        cout << "Library: " << libraryName << endl;
        const Person* staffPtr = &headLibrarian;
        staffPtr->displayRoleInfo();
    }

    void addBook(const Book& newBook) {
        for (size_t i = 0; i < books.size(); i++) {
            if (books[i].getBookId() == newBook.getBookId()) {
                cout << "Book with ID " << newBook.getBookId() << " already exists." << endl;
                return;
            }
        }
        books.push_back(newBook);
        cout << "Book added successfully." << endl;
    }

    void displayAllBooks() const {
        if (books.empty()) {
            cout << "No books available in the library." << endl;
            return;
        }
        cout << "\nLIBRARY BOOK CATALOG (Total Books: " << books.size() << ")" << endl;
        printBookTableHeader();
        for (size_t i = 0; i < books.size(); i++) {
            books[i].displayBook();
        }
        printBookTableFooter();
    }

    void displaySingleBook(const Book* book) const {
        printBookTableHeader();
        book->displayBook();
        printBookTableFooter();
    }

    Book* searchBook(int bookId) {
        for (size_t i = 0; i < books.size(); i++) {
            if (books[i].getBookId() == bookId) {
                return &books[i];
            }
        }
        return nullptr;
    }

    Book* searchBook(string title) {
        string query = toLowerText(title);
        for (size_t i = 0; i < books.size(); i++) {
            if (toLowerText(books[i].getTitle()).find(query) != string::npos) {
                return &books[i];
            }
        }
        return nullptr;
    }

    void registerStudent(int id, string name, string department) {
        for (size_t i = 0; i < students.size(); i++) {
            if (students[i]->getId() == id) {
                cout << "Student with ID " << id << " is already registered." << endl;
                return;
            }
        }
        Student* newStudent = new Student(id, name, department);
        students.push_back(newStudent);
        cout << "Student registered successfully." << endl;
    }

    void displayAllStudents() const {
        if (students.empty()) {
            cout << "No students registered in the library." << endl;
            return;
        }
        cout << "\nREGISTERED STUDENTS DIRECTORY (Total Students: " << students.size() << ")" << endl;
        printStudentTableHeader();
        for (size_t i = 0; i < students.size(); i++) {
            Person* personPtr = students[i];
            personPtr->displayRoleInfo();
        }
        printStudentTableFooter();
    }

    Student* findStudent(int studentId) {
        for (size_t i = 0; i < students.size(); i++) {
            if (students[i]->getId() == studentId) {
                return students[i];
            }
        }
        return nullptr;
    }

    void issueBookToStudent(int bookId, int studentId) {
        Book* book = searchBook(bookId);
        if (book == nullptr) {
            cout << "Book not found." << endl;
            return;
        }
        if (!book->getAvailability()) {
            cout << "Book is already issued." << endl;
            return;
        }
        Student* student = findStudent(studentId);
        if (student == nullptr) {
            cout << "Student not found." << endl;
            return;
        }
        book->issueBook(studentId);
        student->incrementIssuedBooks();
        cout << "Book '" << book->getTitle() << "' issued successfully to " << student->getName() << "." << endl;
    }

    void returnBookFromStudent(int bookId) {
        Book* book = searchBook(bookId);
        if (book == nullptr) {
            cout << "Book not found." << endl;
            return;
        }
        if (book->getAvailability()) {
            cout << "Book is already available in the library." << endl;
            return;
        }
        int studentId = book->getIssuedToStudentId();
        Student* student = findStudent(studentId);
        if (student != nullptr) {
            student->decrementIssuedBooks();
        }
        book->returnBook();
        cout << "Book '" << book->getTitle() << "' returned successfully." << endl;
    }
};

void showMenu() {
    cout << "\n+---------------------------------------+" << endl;
    cout << "|       LIBRARY MANAGEMENT SYSTEM       |" << endl;
    cout << "+---------------------------------------+" << endl;
    cout << "|  1. Add Book                          |" << endl;
    cout << "|  2. Display All Books                 |" << endl;
    cout << "|  3. Search Book                       |" << endl;
    cout << "|  4. Register Student                  |" << endl;
    cout << "|  5. Display Students                  |" << endl;
    cout << "|  6. Issue Book                        |" << endl;
    cout << "|  7. Return Book                       |" << endl;
    cout << "|  0. Exit                              |" << endl;
    cout << "+---------------------------------------+" << endl;
    cout << "Enter your choice: ";
}

void inputBookDetails(int& id, string& title, string& author) {
    cout << "Enter Book ID: ";
    cin >> id;
    cin.ignore();
    cout << "Enter Book Title: ";
    getline(cin, title);
    cout << "Enter Book Author: ";
    getline(cin, author);
}

bool isAllDigits(const string& str) {
    if (str.empty()) return false;
    for (size_t i = 0; i < str.size(); i++) {
        if (!isdigit(static_cast<unsigned char>(str[i]))) {
            return false;
        }
    }
    return true;
}

string trimWhitespace(const string& str) {
    size_t first = str.find_first_not_of(" \t\r\n");
    if (first == string::npos) return "";
    size_t last = str.find_last_not_of(" \t\r\n");
    return str.substr(first, last - first + 1);
}

int main() {
    Librarian defaultLibrarian(101, "System Librarian", "LIB-01");
    Library library("Central City Library", defaultLibrarian);

    int choice;
    do {
        showMenu();
        if (!(cin >> choice)) {
            cin.clear();
            cin.ignore(10000, '\n');
            cout << "Invalid input. Please enter a number." << endl;
            continue;
        }

        if (choice == 1) {
            int id;
            string title, author;
            inputBookDetails(id, title, author);
            Book newBook(id, title, author);
            library.addBook(newBook);
        } else if (choice == 2) {
            library.displayAllBooks();
        } else if (choice == 3) {
            cin.ignore(10000, '\n');
            cout << "Enter Book ID or Book Title to search: ";
            string searchInput;
            getline(cin, searchInput);
            searchInput = trimWhitespace(searchInput);

            if (searchInput.empty()) {
                cout << "Search input cannot be empty." << endl;
            } else if (isAllDigits(searchInput)) {
                int id = stoi(searchInput);
                Book* found = library.searchBook(id);
                if (found != nullptr) {
                    library.displaySingleBook(found);
                } else {
                    cout << "No book found with ID " << id << "." << endl;
                }
            } else {
                Book* found = library.searchBook(searchInput);
                if (found != nullptr) {
                    library.displaySingleBook(found);
                } else {
                    cout << "No book found matching title '" << searchInput << "'." << endl;
                }
            }
        } else if (choice == 4) {
            int id;
            string name, department;
            cout << "Enter Student ID: ";
            cin >> id;
            cin.ignore();
            cout << "Enter Student Name: ";
            getline(cin, name);
            cout << "Enter Student Department: ";
            getline(cin, department);
            library.registerStudent(id, name, department);
        } else if (choice == 5) {
            library.displayAllStudents();
        } else if (choice == 6) {
            int bookId, studentId;
            cout << "Enter Book ID to issue: ";
            cin >> bookId;
            cout << "Enter Student ID: ";
            cin >> studentId;
            library.issueBookToStudent(bookId, studentId);
        } else if (choice == 7) {
            int bookId;
            cout << "Enter Book ID to return: ";
            cin >> bookId;
            library.returnBookFromStudent(bookId);
        } else if (choice == 0) {
            cout << "Exiting Library Management System. Goodbye!" << endl;
        } else {
            cout << "Invalid choice. Try again." << endl;
        }
    } while (choice != 0);

    return 0;
}
