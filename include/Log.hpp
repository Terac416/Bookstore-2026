#ifndef LOG_HPP
#define LOG_HPP
#include <iomanip>
#include "Book.hpp"
#include "Account.hpp"
class Finance {
private:
    double Income, Expense;
public:
    Finance() {
        Income = Expense = 0.0;
    }
    Finance(double income, double expense = 0.0) {
        Income = income;
        Expense = expense;
    }
    friend Finance operator + (const Finance &x, const Finance &y) {
        return Finance(x.Income + y.Income, x.Expense + y.Expense);
    }
    friend Finance operator - (const Finance &x, const Finance &y) {
        return Finance(x.Income - y.Income, x.Expense - y.Expense);
    }
    friend ostream &operator << (ostream &out, const Finance &x) {
        out << "+ " << std::fixed << std::setprecision(2) << x.Income << " ";
        out << "- " << std::fixed << std::setprecision(2) << x.Expense << "\n";
        return out;
    }
};
class FinanceManager {
private:
    MemoryRiver<Finance, 1> FinanceRiver;
public:
    void init() {
        if(!FinanceRiver.file_exists("FinanceRiver.dat")) {
            FinanceRiver.initialise("FinanceRiver.dat");
            FinanceRiver.open();
            Finance tmp = {0.0, 0.0};
            FinanceRiver.write_info(1, 1);
            FinanceRiver.write_T(tmp, 1);
            FinanceRiver.close();        
        }
        else FinanceRiver.initialise("FinanceRiver.dat");
    }
    void add_income(double income) {
        FinanceRiver.open();
        Finance tmp;
        int tim;
        FinanceRiver.get_info(tim, 1);
        FinanceRiver.read_T(tmp, tim);
        FinanceRiver.write_info(tim + 1, 1);
        ++tim;
        tmp = tmp + Finance(income, 0);
        FinanceRiver.write_T(tmp, tim);
        FinanceRiver.close();
    }
    void add_expense(double expense) {
        FinanceRiver.open();
        Finance tmp;
        int tim;
        FinanceRiver.get_info(tim, 1);
        FinanceRiver.read_T(tmp, tim);
        FinanceRiver.write_info(tim + 1, 1);
        ++tim;
        tmp = tmp + Finance(0, expense);
        FinanceRiver.write_T(tmp, tim);
        FinanceRiver.close();
    }
    void queryall() {
        FinanceRiver.open();
        Finance tmp;
        int tim;
        FinanceRiver.get_info(tim, 1);
        FinanceRiver.read_T(tmp, tim);
        FinanceRiver.close();
        std::cout << tmp;
    }
    bool query(int cnt) {
        FinanceRiver.open();
        Finance tmp1, tmp2;
        int tim;
        FinanceRiver.get_info(tim, 1);
        if(!cnt) {
            std::cout << "\n";
            FinanceRiver.close();
            return 1;
        }
        if(cnt >= tim) return 0;
        FinanceRiver.read_T(tmp1, tim);
        FinanceRiver.read_T(tmp2, tim - cnt);
        FinanceRiver.close();
        std::cout << tmp1 - tmp2;
        return 1;
    }
};
struct Log {
    int UserID;
    String<510> Operation;

};
class LogManager {

};
#endif