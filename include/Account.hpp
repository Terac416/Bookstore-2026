#ifndef ACCOUNT_HPP
#define ACCOUNT_HPP
#include "BlockList.hpp"
#include "String.hpp"
using std::vector;
using std::pair;
struct Account {
    String<35> Password;
    String<35> UserID, Username;
    int privilege;
    Account() { Password = UserID = Username = String<35>(); privilege = 0; }
    Account(String<35> userid, String<35> pasword, String<35> username, int privilege_) {
        UserID = userid;
        Password = pasword;
        Username = username;
        privilege = privilege_;
    }
    friend bool operator < (const Account &x, const Account &y) {
        return x.UserID < y.UserID;
    }
    friend bool operator == (const Account &x, const Account &y) {
        return x.UserID == y.UserID;
    }
    friend bool operator != (const Account &x, const Account &y) {
        return x.UserID != y.UserID;
    }
};
class AccountManager {
private:
    BlockList<String<35>, Account> ac;
    vector<pair<Account, int>> User_stack;
public:
    Account now;
    void init() {
        ac.init("Account.dat");
        User_stack.clear();
        User_stack.push_back({Account(), -1});
        now = Account();
        if(ac.find(String<35>("root")).empty()) {
            Account tmp = Account(String<35>("root"), String<35>("sjtu"), String<35>("root"), 7);
            ac.ins(String<35>("root"), tmp);
        }
    }
    Account get_account(String<35> UserID) {
        vector<Account> vc = ac.find(UserID);
        return vc.empty() ? Account() : vc.front();
    }
    int get_select() {
        return User_stack.back().second;
    }
    void select(int id) {
        if(!User_stack.size()) return;
        User_stack.back().second = id;
    }
    bool su(String<35> UserID, String<35> Password) {
        Account acnt = get_account(UserID);
        if(acnt == Account() || (acnt.Password != Password && Password.len) || (!Password.len && now.privilege <= acnt.privilege)) return 0;
        now = acnt;
        User_stack.push_back({now, -1});
        return 1;
    }
    bool logout() {
        if(User_stack.size() == 1) return 0;
        User_stack.pop_back();
        now = User_stack.back().first;
        return 1;
    }
    bool register_account(String<35> UserID, String<35> Password, String<35> Username) {
        Account acnt = get_account(UserID);
        if(acnt != Account()) return 0;
        acnt.UserID = UserID;
        acnt.Password = Password;
        acnt.Username = Username;
        acnt.privilege = 1;
        ac.ins(UserID, acnt);
        return 1;
    }
    bool change_password(String<35> UserID, String<35> CurrentPassword, String<35> NewPassword) {
        Account acnt = get_account(UserID);
        if(acnt == Account() || (CurrentPassword != acnt.Password && CurrentPassword.len) || (!CurrentPassword.len && now.privilege != 7)) return 0;
        acnt.Password = NewPassword;
        ac.modify(UserID, acnt);
        return 1;
    }
    bool add_account(String<35> UserID, String<35> Password, int privilege, String<35> Username) {
        if(now.privilege <= privilege) return 0;
        Account acnt = get_account(UserID);
        if(acnt != Account()) return 0;
        acnt.UserID = UserID;
        acnt.Password = Password;
        acnt.Username = Username;
        acnt.privilege = privilege;
        ac.ins(UserID, acnt);
        return 1;
    }
    bool del_account(String<35> UserID) {
        Account acnt = get_account(UserID);
        if(acnt == Account()) return 0;
        for(auto x : User_stack) if(x.first.UserID == UserID) return 0;
        ac.del(UserID, acnt);
        return 1;
    }
};

#endif