#ifndef COMMAND_HPP
#define COMMAND_HPP
#include <iostream>
#include <vector>

#include "Account.hpp"
#include "Book.hpp"
#include "Log.hpp"
#include "String.hpp"
using std::vector;
using std::string;

class Command {
private:
    AccountManager am;
    BookManager bm;
    LogManager lm;
    bool isalpha(char c) {
        return (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z');
    }
    bool isdigit(char c) {
        return c >= '0' && c <= '9';
    }
    bool isvisible(char ch) {
        unsigned char c = static_cast<unsigned char>(ch);
        return c >= 33 && c <= 126;
    }
    bool check1(string s) {//UserID, Password, CurrentPassword, NewPassword
        if(s.empty()) return 0;
        if(s.size() > 30) return 0;
        for(int i = 0; i < s.size(); i++)
            if(!isvisible(s[i]) || !isalpha(s[i]) && !isdigit(s[i]) && s[i] != '_') return 0;
        return 1;
    }
    bool check2(string s) {//UserName
        if(s.empty()) return 0;
        if(s.size() > 30) return 0;
        for(int i = 0; i < s.size(); i++)
            if(!isvisible(s[i])) return 0;
        return 1;
    }
    bool check3(string s) {//privilege
        if(s.empty()) return 0;
        if(s.size() > 1) return 0;
        return s[0] == '0' || s[0] == '1' || s[0] == '3' || s[0] == '7';
    }
    bool check4(string s) {//ISBN
        if(s.empty()) return 0;
        if(s.size() > 20) return 0;
        for(int i = 0; i < s.size(); i++)
            if(!isvisible(s[i])) return 0;
        return 1;
    }
    bool check5(string s) {//BookName, Author
        if(s.empty()) return 0;
        if(s.size() > 60) return 0;
        for(int i = 0; i < s.size(); i++)
            if(!isvisible(s[i]) || s[i] == '"') return 0;
        return 1;
    }
    bool check6(string s) {//TotalCost
        if(s.empty() || s.size() > 13) return 0;
        if(s[0] == '0' && s.size() > 1 && s[1] != '.') return 0;
        int i = 0, n = s.size();
        while(i < n && isdigit(s[i])) i++;
        if(i == 0) return 0;
        if(i == n) return 1;
        if(s[i] != '.') return 0;
        i++;
        int frac = 0;
        while(i < n && isdigit(s[i])) { i++; frac++; }
        return i == n && frac >= 1 && frac <= 2;
    }
    bool check7(string s) {//Quantity, Count
        if(s.empty()) return 0;
        if(s.size() > 10) return 0;
        if(s.size() > 1 && s[0] == '0') return 0;
        long long res = 0;
        for(int i = 0; i < s.size(); i++) {
            if(!isdigit(s[i])) return 0;
            res = res * 10 + (s[i] - '0');
        }
        if(res > 2147483647) return 0;
        return 1;
    }
    int check8(string s) {//NewPassword
        if(s.empty()) return 0;
        string t = "";
        for(int i = 0; i < s.size(); i++) {
            t += s[i];
            if(t == "-ISBN=") return 1;
            if(t == "-name=") return 2;
            if(t == "-author=") return 3;
            if(t == "-keyword=") return 4;
            if(t == "-price=") return 5;
        }
        return 0;
    }
    bool check9(string s) { //Keyword
        if(s.empty()) return 0;
        if(s.size() > 60) return 0;
        for(int i = 0; i < s.size(); i++)
            if(!isvisible(s[i]) || s[i] == '"' || s[i] == '|') return 0;
        return 1;
    }
    bool check10(string s) { //Keyword
        if(s.empty()) return 0;
        if(s.size() > 60) return 0;
        for(int i = 0; i < s.size(); i++) {
            if(!isvisible(s[i]) || s[i] == '"') return 0;
            if(s[i] == '|' && (!i || s[i - 1] == '|' || i == s.size() - 1)) return 0;
        }
        return 1;
    }
    bool check11(string s) { //Keyword
        if(s.empty()) return 0;
        if(s.size() > 60) return 0;
        vector<string> kw;
        string t = "";
        for(int i = 0; i < s.size(); i++) {
            if(!isvisible(s[i]) || s[i] == '"') return 0;
            if(s[i] == '|' && (!i || s[i - 1] == '|' || i == s.size() - 1)) return 0;
            if(s[i] == '|') { if(t != "") kw.push_back(t); t = ""; }
            else t += s[i];
        }
        if(t != "") kw.push_back(t);
        for(int i = 0; i < kw.size(); i++)
            for(int j = i + 1; j < kw.size(); j++)
                if(kw[i] == kw[j]) return 0;
        return 1;
    }
    int calc(string s) {
        int res = 0;
        for(int i = 0; i < s.size(); i++)
            res = res * 10 + (s[i] - '0');
        return res;
    }
    double calc_db(string s) {
        double res = 0;
        int i = 0;
        for(; i < s.size(); i++)
            if(s[i] == '.') break;
            else res = res * 10 + (s[i] - '0');
        if(i < s.size() && s[i] == '.') {
            double frac = 0.1;
            for(i++; i < s.size(); i++) {
                res += frac * (s[i] - '0');
                frac *= 0.1;
            }
        }
        return res;
    }

public:
    void init() {
        am.init();
        bm.init();
        lm.init();
    }
    String<315> get_command(const vector<string> &tokens) {
        string s = "";
        for(int i = 0; i < (int)tokens.size(); i++) {
            if(i) s += " ";
            s += tokens[i];
        }
        return String<315>(s);
    }
    void Invalid() { std::cout << "Invalid\n"; }
    void su(vector<string> tokens) {
        if(tokens.size() > 3 || tokens.size() < 2) return Invalid();
        else {
            if(tokens.size() == 2) {
                if(!check1(tokens[1]) || !am.su(String<35>(tokens[1]), String<35>())) return Invalid();
                else bm.select_id = am.get_select();
            }
            else {
                if(!check1(tokens[1]) || !check1(tokens[2]) || !am.su(String<35>(tokens[1]), String<35>(tokens[2]))) return Invalid();
                else bm.select_id = am.get_select();
            }
        }
        lm.addLog(am.now.UserID, get_command(tokens), am.now.privilege == 3);
    }
    void logout(vector<string> tokens) {
        if(tokens.size() != 1 || am.now.privilege < 1) return Invalid();
        String<35> UserID(am.now.UserID);
        bool flg = am.now.privilege == 3;
        if(!am.logout()) return Invalid();
        else bm.select_id = am.get_select();
        lm.addLog(UserID, get_command(tokens), flg);
    }
    void register_account(vector<string> tokens) {
        if(tokens.size() != 4 || !check1(tokens[1]) || !check1(tokens[2]) || !check2(tokens[3])) return Invalid();
        else if(!am.register_account(String<35>(tokens[1]), String<35>(tokens[2]), String<35>(tokens[3]))) return Invalid();
        lm.addLog(am.now.UserID, get_command(tokens), am.now.privilege == 3);
    }
    void change_password(vector<string> tokens) {
        if(am.now.privilege < 1 || tokens.size() != 4 && tokens.size() != 3) return Invalid();
        else {
            if(tokens.size() == 3 && (!check1(tokens[1]) || !check1(tokens[2]) || am.now.privilege != 7)) return Invalid();
            else if(tokens.size() == 4 && (!check1(tokens[1]) || !check1(tokens[2]) || !check1(tokens[3]))) return Invalid();
            else {
                String<35> UserID = String<35>(tokens[1]);
                String<35> CurrentPassword = String<35>(tokens.size() == 4 ? tokens[2] : "");
                String<35> NewPassword = String<35>(tokens.size() == 4 ? tokens[3] : tokens[2]);
                if(!am.change_password(UserID, CurrentPassword, NewPassword)) return Invalid();
            }
        }
        lm.addLog(am.now.UserID, get_command(tokens), am.now.privilege == 3);
    }
    void add_account(vector<string> tokens) {
        if(am.now.privilege < 3 || tokens.size() != 5 || !check1(tokens[1]) || !check1(tokens[2]) || !check3(tokens[3]) || !check2(tokens[4])) return Invalid();
        else if(!am.add_account(String<35>(tokens[1]), String<35>(tokens[2]), tokens[3][0] - '0', String<35>(tokens[4]))) return Invalid();
        if(tokens[3][0] - '0' == 3) lm.addEmployee(String<35>(tokens[1]));
        lm.addLog(am.now.UserID, get_command(tokens), am.now.privilege == 3);
    }
    void del_account(vector<string> tokens) {
        if(am.now.privilege < 7 || tokens.size() != 2 || !check1(tokens[1])) return Invalid();
        else if(!am.del_account(String<35>(tokens[1]))) return Invalid();
        lm.addLog(am.now.UserID, get_command(tokens), am.now.privilege == 3);
    }
    void show_book(vector<string> tokens) {
        if(am.now.privilege < 1 || tokens.size() > 2) return Invalid();
        else if(tokens.size() == 1) {
            bm.query_all();
        }
        else {
            string s = "";
            int cs = 0;
            for(int i = 0; i < tokens[1].size(); i++) {
                s += tokens[1][i];
                if(cs) continue;
                if(s == "-ISBN=") cs = 1, s = "";
                else if(s == "-name=") cs = 2, s = "";
                else if(s == "-author=") cs = 3, s = "";
                else if(s == "-keyword=") cs = 4, s = "";
            }
            if(!cs) return Invalid();
            else if(cs != 1) {
                if(s.size() < 2 || s[0] != '"' || s[s.size() - 1] != '"') {
                    return Invalid();
                }
                s.pop_back();
                s.erase(s.begin());
            }
            if(s.empty()) return Invalid();
            if(cs == 1) {
                if(!check4(s)) return Invalid();
                else bm.queryISBN(s);
            }
            else if(cs == 2) {
                if(!check5(s)) return Invalid();
                else bm.queryBookName(s);
            }
            else if(cs == 3) {
                if(!check5(s)) return Invalid();
                else bm.queryAuthor(s);
            }
            else {
                if(!check9(s)) return Invalid();
                else bm.queryKeyword(s);
            }
        }
        lm.addLog(am.now.UserID, get_command(tokens), am.now.privilege == 3);
    }
    void buy_book(vector<string> tokens) {
        if(am.now.privilege < 1 || tokens.size() != 3) return Invalid();
        else {
            if(!check4(tokens[1]) || !check7(tokens[2])) return Invalid();
            else {
                double income = bm.buy(String<25>(tokens[1]), calc(tokens[2]));
                if(income < 0) return Invalid();
                else lm.add_income(am.now.UserID, get_command(tokens), income);
            }
        }
        lm.addLog(am.now.UserID, get_command(tokens), am.now.privilege == 3);
    }
    void select(vector<string> tokens) {
        if(am.now.privilege < 3 || tokens.size() != 2) return Invalid();
        else {
            if(!check4(tokens[1])) return Invalid();
            else {
                bm.select_book(tokens[1]);
                am.select(bm.select_id);
            }
        }
        lm.addLog(am.now.UserID, get_command(tokens), am.now.privilege == 3);
    }
    void modify(vector<string> tokens) {
        if(am.now.privilege < 3 || tokens.size() > 6 || tokens.size() < 2) return Invalid();
        else {
            bool vis[6];
            memset(vis, 0, sizeof(vis));
            for(int i = 1; i < tokens.size(); i++) {
                int k = check8(tokens[i]);
                if(!k) return Invalid();
                if(vis[k]) return Invalid();
                vis[k] = 1;
            }
            string tokens2[6];
            for(int i = 1; i <= 5; i++) tokens2[i] = "";
            for(int i = 1; i < tokens.size(); i++) {
                int k = check8(tokens[i]);
                string s = tokens[i];
                while(s[0] != '=') s.erase(s.begin());
                s.erase(s.begin());
                if(k != 1 && k != 5 && (s.size() < 2 || s[0] != '"' || s[s.size() - 1] != '"')) return Invalid();
                if(k != 1 && k != 5) s.pop_back(), s.erase(s.begin());
                tokens2[k] = s;
                if(k == 1 && !check4(s)) return Invalid();
                if(k == 2 && !check5(s)) return Invalid();
                if(k == 3 && !check5(s)) return Invalid();
                if(k == 4 && !check11(s)) return Invalid();
                if(k == 5 && !check6(s)) return Invalid();
            }
            for(int i = 1; i <= 5; i++) {
                if(!vis[i]) continue;
                string s = tokens2[i];
                if(i == 1) {
                    if(!bm.modifyISBN(s)) return Invalid();
                }
                else if(i == 2) {
                    if(!bm.modifyBookName(s)) return Invalid();
                }
                else if(i == 3) {
                    if(!bm.modifyAuthor(s)) return Invalid();
                }
                else if(i == 4) {
                    if(!bm.modifyKeyword(s)) return Invalid();
                }
                else if(i == 5) {
                    if(!bm.modifyPrice(calc_db(s))) return Invalid();
                }
            }
        }
        lm.addLog(am.now.UserID, get_command(tokens), am.now.privilege == 3);
    }
    void import(vector<string> tokens) {
        if(am.now.privilege < 3 || tokens.size() != 3) { return Invalid(); } 
        else if(!check7(tokens[1]) || !check6(tokens[2])) return Invalid();
        else {
            int q = calc(tokens[1]);
            double cost = calc_db(tokens[2]);
            if(q <= 0 || cost <= 0) return Invalid();
            else if(!bm.import(q)) return Invalid();
            else lm.add_expense(am.now.UserID, get_command(tokens), cost);
        }
        lm.addLog(am.now.UserID, get_command(tokens), am.now.privilege == 3);
    }
    void show_finance(vector<string> tokens) {
        if(am.now.privilege < 7 || tokens.size() < 2 || tokens.size() > 3) return Invalid();
        else if(tokens[1] != "finance") return Invalid();
        else {
            if(tokens.size() == 2) lm.queryall();
            else {
                if(!check7(tokens[2])) return Invalid();
                else if(!lm.query(calc(tokens[2]))) return Invalid();
            }
        }
        lm.addLog(am.now.UserID, get_command(tokens), am.now.privilege == 3);
    }
    void report_finance(vector<string> tokens) {
        if(tokens.size() == 2 && am.now.privilege >= 7) lm.report_finance();
        else return Invalid();
        lm.addLog(am.now.UserID, get_command(tokens), am.now.privilege == 3);
    }
    void report_employee(vector<string> tokens) {
        if(tokens.size() == 2 && am.now.privilege >= 7) lm.qryEmployee();
        else return Invalid();
        lm.addLog(am.now.UserID, get_command(tokens), am.now.privilege == 3);

    }
    void log(vector<string> tokens) {
        if(tokens.size() == 1 && am.now.privilege >= 7) lm.qryLog();
        else return Invalid();
        lm.addLog(am.now.UserID, get_command(tokens), am.now.privilege == 3);
    }
    vector<string> cut_command(const std::string &cmd) {
        string tk = "";
        vector<string> tokens;
        for(int i = 0; i < cmd.size(); i++) {
            if(cmd[i] == ' ') {
                if(!tk.empty()) {
                    tokens.push_back(tk);
                    tk = "";
                }
            }
            else tk += cmd[i];
        }
        if(!tk.empty()) tokens.push_back(tk);
        return tokens;
    }
    vector<string> cut_command2(const std::string &cmd) {
        string tk = "";
        vector<string> tokens;
        bool quote_exist = 0;
        for(int i = 0; i < cmd.size(); i++) {
            if(cmd[i] == ' ' && !quote_exist) {
                if(!tk.empty()) {
                    tokens.push_back(tk);
                    tk = "";
                }
            }
            else {
                if(cmd[i] == '"') {
                    if(!quote_exist && (tk == "-name=" || tk == "-author=" || tk == "-keyword=")) quote_exist = 1;
                    else quote_exist = 0;
                }
                tk += cmd[i];
            }
        }
        if(!tk.empty()) tokens.push_back(tk);
        return tokens;
    }
    bool run_command(const std::string &cmd) {
        vector<string> tokens = cut_command(cmd);
        if(tokens.empty()) return 1;
        if(tokens.size() == 1 && (tokens[0] == "quit" || tokens[0] == "exit")) return 0;
        if (tokens[0] == "su") su(tokens);
        else if(tokens[0] == "logout") logout(tokens);
        else if(tokens[0] == "register") register_account(tokens);
        else if(tokens[0] == "passwd") change_password(tokens);
        else if(tokens[0] == "useradd") add_account(tokens);
        else if(tokens[0] == "delete") del_account(tokens);
        else if(tokens[0] == "show" && (tokens.size() == 1 || tokens[1] != "finance")) {
            vector<string> tokens2 = cut_command2(cmd);
            show_book(tokens2);
        }
        else if(tokens[0] == "buy") buy_book(tokens);
        else if(tokens[0] == "select") select(tokens);
        else if(tokens[0] == "modify") {
            vector<string> tokens2 = cut_command2(cmd);
            modify(tokens2);
        }
        else if(tokens[0] == "import") import(tokens);
        else if(tokens[0] == "show") show_finance(tokens);
        else if(tokens[0] == "report" && tokens.size() > 1 && tokens[1] == "finance")  report_finance(tokens);
        else if(tokens[0] == "report" && tokens.size() > 1 && tokens[1] == "employee") report_employee(tokens);
        else if(tokens[0] == "log") log(tokens);
        else Invalid();
        return 1;
    }
};
#endif //COMMAND_HPP
