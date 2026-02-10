#include <map>
#include <string>
#include <iostream>
#include <vector>
class Book {
private:
    std::string title;
    std::string author;
    std::string isbn;
    bool isBorrowed;

public:
    Book(std::string t, std::string a, std::string i)
        : title(t), author(a), isbn(i), isBorrowed(false) {}


    std::string getTitle() const { return title; }
    std::string getAuthor() const { return author; }
    std::string getISBN() const { return isbn; }
    bool getBorrowStatus() const { return isBorrowed; }


    void setBorrowStatus(bool status) { isBorrowed = status; }
};

class Member {
protected:
    std::string name;
    int member_id;
    std::vector<Book*> borrowedBooks;

public:
    Member(std::string n, int id) : name(n), member_id(id) {}
    virtual ~Member() {}

    virtual int getBorrowLimit() const = 0;

    bool borrowBook(Book* book) {
        if ((int)borrowedBooks.size() >= getBorrowLimit()) {
            std::cout << "Borrow limit reached.\n";
            return false;
        }
        borrowedBooks.push_back(book);
        return true;
    }

    void returnBook(Book* book) {
        for (auto it = borrowedBooks.begin(); it != borrowedBooks.end(); ++it) {
            if (*it == book) {
                borrowedBooks.erase(it);
                break;
            }
        }
    }

    int getId() const { return member_id; }
};
class RegularMember : public Member {
public:
    RegularMember(std::string n, int id) : Member(n, id) {}

    int getBorrowLimit() const override {
        return 3;
    }
};
class PremiumMember : public Member {
public:
    PremiumMember(std::string n, int id) : Member(n, id) {}

    int getBorrowLimit() const override {
        return 5;
    }
};
class AbstractLibrary {
public:
    virtual void addBook(Book* book) = 0;
    virtual void borrowBook(int memberId, const std::string& isbn) = 0;
    virtual void returnBook(int memberId, const std::string& isbn) = 0;

    virtual ~AbstractLibrary() {}
};
class BookRepository {
private:
    std::map<std::string, Book*> books;

public:
    void add(Book* book) {
        books[book->getISBN()] = book;
    }

    Book* findByISBN(const std::string& isbn) {
        if (books.count(isbn)) {
            return books[isbn];
        }
        return nullptr;
    }
};
class MyLibrary : public AbstractLibrary {
private:
    BookRepository repository;
    std::vector<Member*> members;

public:
    void registerMember(Member* member) {
        members.push_back(member);
    }

    Member* findMember(int id) {
        for (auto m : members) {
            if (m->getId() == id) return m;
        }
        return nullptr;
    }

    void addBook(Book* book) override {
        repository.add(book);
    }

    void borrowBook(int memberId, const std::string& isbn) override {
        Member* member = findMember(memberId);
        Book* book = repository.findByISBN(isbn);

        if (!member || !book || book->getBorrowStatus()) {
            std::cout << "Borrowing failed.\n";
            return;
        }

        if (member->borrowBook(book)) {
            book->setBorrowStatus(true);
            std::cout << "Book borrowed successfully.\n";
        }
    }

    void returnBook(int memberId, const std::string& isbn) override {
        Member* member = findMember(memberId);
        Book* book = repository.findByISBN(isbn);

        if (!member || !book) return;

        member->returnBook(book);
        book->setBorrowStatus(false);
        std::cout << "Book returned successfully.\n";
    }
};
int main() {
    MyLibrary library;

    Book b1("Clean Code", "Robert Martin", "111");
    Book b2("C++ Primer", "Lippman", "222");

    library.addBook(&b1);
    library.addBook(&b2);

    RegularMember r1("Ama", 1);
    PremiumMember p1("Kwame", 2);

    library.registerMember(&r1);
    library.registerMember(&p1);

    library.borrowBook(1, "111");
    library.borrowBook(2, "222");

    library.returnBook(1, "111");

    return 0;
}
