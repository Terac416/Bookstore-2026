#ifndef LOG_HPP
#define LOG_HPP
#include <iomanip>
#include "BlockList.hpp"
#include "MemoryRiver.hpp"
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
class Log {
private:
    String<35> UserID;
    String<315> Operation;
public:
    Log() { UserID = String<35>(), Operation = String<315>(); }
    Log(String<35> userid, String<315> operation) {
        UserID = userid, Operation = operation;
    }
    friend ostream &operator << (ostream &out, const Log &x) {
        out << x.UserID << ": " << x.Operation;
        return out;
    }

};
class FinanceLog {
private:
    Log logs;
    Finance finance;
public:
    FinanceLog() = default;
    FinanceLog(String<35> UserID, String<315> Operation, Finance finance_) : logs(UserID, Operation), finance(finance_) {}
    friend ostream &operator << (ostream &out, const FinanceLog &x) {
        out << x.logs << " " << x.finance;
        return out;
    }
};
class EmployeeLog {
public:
    int tim;
    Log logs;
    EmployeeLog() { tim = 0; }
    EmployeeLog(int Tim, String<35> UserID, String<315> Operation) : tim(Tim), logs(UserID, Operation) {}
    EmployeeLog(int Tim, Log logs_) : tim(Tim), logs(logs_) {}
    bool operator < (const EmployeeLog &x) const {
        return tim < x.tim;
    }
    friend ostream &operator << (ostream &out, const EmployeeLog &x) {
        out << x.tim << " " << x.logs;
        return out;
    }
    
};
class LogManager {    
private:
    MemoryRiver<Finance, 1> FinanceRiver;
    MemoryRiver<FinanceLog, 1> FlogRiver;
    MemoryRiver<String<35>, 1> EmployeeIDRiver;
    MemoryRiver<Log, 1> LogRiver;
    BlockList<String<35>, EmployeeLog> EmployeeList;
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
        FlogRiver.initialise("FinanceLogRiver.dat");
        EmployeeIDRiver.initialise("EmployeeIDRiver.dat");
        LogRiver.initialise("LogRiver.dat");
        EmployeeList.init("EmployeeRiver.dat");

    }
    void add_income(String<35> UserID, String<315> Operation, double income) {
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
        FlogRiver.open();
        FlogRiver.get_info(tim, 1);
        FlogRiver.write_info(tim + 1, 1);
        ++tim;
        FinanceLog tmp2(UserID, Operation, Finance(income, 0));
        FlogRiver.write_T(tmp2, tim);
        FlogRiver.close();
    }
    void add_expense(String<35> UserID, String<315> Operation, double expense) {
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
        FlogRiver.open();
        FlogRiver.get_info(tim, 1);
        FlogRiver.write_info(tim + 1, 1);
        ++tim;
        FinanceLog tmp2(UserID, Operation, Finance(0, expense));
        FlogRiver.write_T(tmp2, tim);
        FlogRiver.close();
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
    void report_finance() {
        FinanceLog tmp;
        int tim;
        FlogRiver.open();
        FlogRiver.get_info(tim, 1);
        for(int i = 1; i <= tim; i++) {
            FlogRiver.read_T(tmp, i);
            std::cout << tmp;
        }
        FlogRiver.close();
    }
    void addLog(String<35> UserID, String<315> Command, bool flg) {
        LogRiver.open();
        int tim;
        LogRiver.get_info(tim, 1);
        ++tim;
        LogRiver.write_info(tim, 1);
        Log tmp(UserID, Command);
        LogRiver.write_T(tmp, tim);
        LogRiver.close();
        if(flg) {
            EmployeeList.ins(UserID, EmployeeLog(tim, tmp));
        }
    }
    void qryLog() {
        LogRiver.open();
        int tim;
        LogRiver.get_info(tim, 1);
        if(tim > 0) std::cout << "\n--- Operations Transaction ---\n";
        for(int i = 1; i <= tim; i++) {
            Log tmp;
            LogRiver.read_T(tmp, i);
            std::cout << tmp << "\n";
        }
        LogRiver.close();
        FlogRiver.open();
        int ftim;
        FlogRiver.get_info(ftim, 1);
        FlogRiver.close();
        if(ftim > 0) {
            std::cout << "\n--- Financial Transactions ---\n";
            report_finance();
        }
    }
    void addEmployee(String<35> UserID) {
        EmployeeIDRiver.open();
        int cnt;
        EmployeeIDRiver.get_info(cnt, 1);
        ++cnt;
        EmployeeIDRiver.write_info(cnt, 1);
        EmployeeIDRiver.write_T(UserID, cnt);
        EmployeeIDRiver.close();    
    }
    void qryEmployee() {
        EmployeeIDRiver.open();
        int cnt;
        EmployeeIDRiver.get_info(cnt, 1);
        for(int i = 1; i <= cnt; i++) {
            String<35> UserID;
            EmployeeIDRiver.read_T(UserID, i);
            vector<EmployeeLog> vc = EmployeeList.find(UserID);
            for(auto x : vc) std::cout << x << "\n";
            std::cout << "\n";
        }
        EmployeeIDRiver.close();
    }
};
#endif
