#ifndef BOOK_HPP
#define BOOK_HPP
#include <iostream>
#include <iomanip>
#include "BlockList.hpp"
#include "String.hpp"
#include "MemoryRiver.hpp"
#include "Account.hpp"
using std::ostream;
struct Book {
    int BookID;
    String<25> ISBN;
    String<65> BookName, Author;
    String<65> Keyword;
    int Quantity;
    double Price;
    Book() {
        BookID = Quantity = 0;
        Price = 0.0;
        ISBN = String<25>();
        BookName = String<65>();
        Author = String<65>();
        Keyword = String<65>();
    }
    friend bool operator == (const Book &x, const Book &y) {
        return x.ISBN == y.ISBN;
    }
    friend bool operator != (const Book &x, const Book &y) {
        return x.ISBN != y.ISBN;
    }
    friend bool operator < (const Book &x, const Book &y) {
        return x.ISBN < y.ISBN;
    }
    friend ostream &operator << (ostream &out, const Book &x) {
        out << x.ISBN << "\t" << x.BookName << "\t" << x.Author << "\t" << x.Keyword << "\t";
        out << std::fixed << std::setprecision(2) << x.Price << "\t" << x.Quantity << "\n";
        return out;
    }
};
class BookManager {
private:
    BlockList<String<25>, int> ISBNList;
    BlockList<String<65>, int> BookNameList;
    BlockList<String<65>, int> AuthorList;
    BlockList<String<65>, int> KeywordList;
    MemoryRiver<Book, 1> BookRiver;
public:
    int select_id;
    void init() {
        select_id = -1;
        BookRiver.initialise("BookRiver.dat");
        ISBNList.init("ISBNList.dat");
        BookNameList.init("BookNameList.dat");
        AuthorList.init("AuthorList.dat");
        KeywordList.init("KeywordList.dat");
    }
    int new_id() {
        BookRiver.open();
        int tmp;
        BookRiver.get_info(tmp, 1);
        ++tmp;
        BookRiver.write_info(tmp, 1);
        BookRiver.close();
        return tmp;
    }
    Book get_book(int BookID) {
        Book tmp;
        BookRiver.open();
        BookRiver.read_T(tmp, BookID);
        BookRiver.close();
        return tmp;
    }
    void query_all() {
        BookRiver.open();
        vector<Book> vc = BookRiver.query_all();
        BookRiver.close();
        sort(vc.begin(), vc.end());
        for(auto x : vc) std::cout << x;
        if(!vc.size()) std::cout << "\n";
    }
    void queryISBN(String<25> ISBN) {
        vector<int> id = ISBNList.find(ISBN);
        vector<Book> bk;
        for(auto x : id) bk.push_back(get_book(x));
        sort(bk.begin(), bk.end());
        for(auto u : bk)
            std::cout << u;
        if(!bk.size()) std::cout << "\n";
    }

    void queryBookName(String<65> BookName) {
        vector<int> id = BookNameList.find(BookName);
        vector<Book> bk;
        for(auto x : id) bk.push_back(get_book(x));
        sort(bk.begin(), bk.end());
        for(auto u : bk)
            std::cout << u;
        if(!bk.size()) std::cout << "\n";
        
    }
    void queryAuthor(String<65> Author) {
        vector<int> id = AuthorList.find(Author);
        vector<Book> bk;
        for(auto x : id) bk.push_back(get_book(x));
        sort(bk.begin(), bk.end());
        for(auto u : bk)
            std::cout << u;
        if(!bk.size()) std::cout << "\n";
    }
    void queryKeyword(String<65> Keyword) {
        vector<int> id = KeywordList.find(Keyword);
        vector<Book> bk;
        for(auto x : id) bk.push_back(get_book(x));
        sort(bk.begin(), bk.end());
        for(auto u : bk)
            std::cout << u;
        if(!bk.size()) std::cout << "\n";
    }
    double buy(String<25> ISBN, int Quantity) {
        if(Quantity <= 0) return -1;
        vector<int> id = ISBNList.find(ISBN);
        if(!id.size() || get_book(id[0]).Quantity < Quantity) return -1;
        Book tmp = get_book(id[0]);
        tmp.Quantity -= Quantity;
        BookRiver.open();
        BookRiver.write_T(tmp, id[0]);
        BookRiver.close();
        printf("%.2lf\n", tmp.Price * Quantity);
        return tmp.Price * Quantity;
    }
    void select_book(String<25> ISBN) {
        vector<int> bk = ISBNList.find(ISBN);
        if(!bk.size()) {
            select_id = new_id();
            Book new_book = Book();
            new_book.ISBN = ISBN;
            BookRiver.open();
            BookRiver.write_T(new_book, select_id);
            BookRiver.close();
            ISBNList.ins(ISBN, select_id);
        }
        else select_id = bk[0];
    }
    bool modifyISBN(String<25> ISBN) {
        if(select_id == -1) return 0;
        int BookID = select_id;
        Book new_book = get_book(BookID);
        if(ISBNList.find(ISBN).size()) return 0;
        ISBNList.del(new_book.ISBN, BookID);
        ISBNList.ins(ISBN, BookID);
        new_book.ISBN = ISBN;
        BookRiver.open();
        BookRiver.write_T(new_book, BookID);
        BookRiver.close();
        return 1;
    }
    bool modifyBookName(String<65> BookName) {
        if(select_id == -1) return 0;
        int BookID = select_id;
        Book new_book = get_book(BookID);
        BookNameList.del(new_book.BookName, BookID);
        BookNameList.ins(BookName, BookID);
        new_book.BookName = BookName;
        BookRiver.open();
        BookRiver.write_T(new_book, BookID);
        BookRiver.close();
        return 1;
    }
    bool modifyAuthor(String<65> Author) {
        if(select_id == -1) return 0;
        int BookID = select_id;
        Book new_book = get_book(BookID);
        AuthorList.del(new_book.Author, BookID);
        AuthorList.ins(Author, BookID);
        new_book.Author = Author;
        BookRiver.open();
        BookRiver.write_T(new_book, BookID);
        BookRiver.close();
        return 1;
    }
    bool modifyKeyword(String<65> Keyword) {
        if(select_id == -1) return 0;
        vector<string> ck;
        string kw = "";
        for(int i = 0; i < Keyword.len; i++)
            if(Keyword.s[i] == '|') {
                if(kw != "") ck.push_back(kw);
                kw = "";
            }
            else kw += Keyword.s[i];
        if(kw != "") ck.push_back(kw);
        for(int i = 0; i < ck.size(); i++)
            for(int j = i + 1; j < ck.size(); j++)
                if(ck[i] == ck[j]) return 0;
        int BookID = select_id;
        Book new_book = get_book(BookID);
        kw = "";
        for(int i = 0; i < new_book.Keyword.len; i++) {
            if(new_book.Keyword.s[i] == '|') {
                KeywordList.del(String<65>(kw), BookID);
                kw = "";
                continue;
            }
            kw += new_book.Keyword.s[i];
        }
        if(kw != "") {
            KeywordList.del(String<65>(kw), BookID);
        }
        new_book.Keyword = Keyword;
        kw = "";
        for(int i = 0; i < new_book.Keyword.len; i++) {
            if(new_book.Keyword.s[i] == '|') {
                KeywordList.ins(String<65>(kw), BookID);
                kw = "";
                continue;
            }
            kw += new_book.Keyword.s[i];
        }
        if(kw != "") {
            KeywordList.ins(String<65>(kw), BookID);
        }
        BookRiver.open();
        BookRiver.write_T(new_book, BookID);
        BookRiver.close();
        return 1;
    }
    bool modifyPrice(double Price) {
        if(select_id == -1) return 0;
        int BookID = select_id;
        Book new_book = get_book(BookID);
        new_book.Price = Price;
        BookRiver.open();
        BookRiver.write_T(new_book, BookID);
        BookRiver.close();
        return 1;
    }
    bool import(int Quantity) {
        if(select_id == -1) return 0;
        int BookID = select_id;
        Book new_book = get_book(BookID);
        new_book.Quantity += Quantity;
        BookRiver.open();
        BookRiver.write_T(new_book, BookID);
        BookRiver.close();
        return 1;
    }
};

#endif //BOOK_HPP