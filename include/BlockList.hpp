#ifndef BLOCK_LIST_HPP
#define BLOCK_LIST_HPP

#include <fstream>
#include <vector>
#include <cstring>
#include <algorithm>
#include "MemoryRiver.hpp"

using std::string;
using std::fstream;
using std::ifstream;
using std::ofstream;


template<typename T1, typename T2, const int N = 100>
class BlockList {

public: 
    struct node {
        T1 key;
        T2 val;
        node() { }
        node(T1 Key, T2 Val) : key(Key), val(Val) {}
        friend bool operator != (const node &x, const node &y) {
            return x.key != y.key || x.val != y.val;
        }
        friend bool operator == (const node &x, const node &y) {
            return x.key == y.key && x.val == y.val;
        }
        friend bool operator < (const node &x, const node &y) {
            return x.key == y.key ? x.val < y.val : x.key < y.key;
        }
    };
    struct Block {
        node dat[N + 10];
        int len, nxt;
        Block() { memset(dat, 0, sizeof(dat)); len = nxt = 0; }
    };
    struct HeadBlock {
        int id;
        node hd;
        int len;
    };
private:
    MemoryRiver<Block> mr;
    string file_name;
    int fir;
    std::vector<HeadBlock> head;
public:
    void init(string FN = "") {
        file_name = FN;
        bool existed = MemoryRiver<Block>::file_exists(FN);
        mr.initialise(FN);
        mr.open();
        if(existed) {
            mr.get_info(fir, 1);
        }
        else {
            Block tmp = Block();
            fir = mr.write(tmp);
            mr.write_info(fir, 1);
        }
        int now = fir;
        Block tmp = Block();
        while(now) {
            mr.read(tmp, now);
            head.push_back({now, tmp.dat[0], tmp.len});
            now = tmp.nxt;
        }
        mr.close();
    }
    void split(int index) {
        Block tmp1 = Block(), tmp2 = Block(); 
        mr.read(tmp1, index);
        int len = tmp1.len / 2;
        for(int i = len; i < tmp1.len; i++)
            tmp2.dat[i - len] = tmp1.dat[i], tmp1.dat[i] = node();
        tmp2.len = tmp1.len - len, tmp1.len = len;
        tmp2.nxt = tmp1.nxt, tmp1.nxt = mr.write(tmp2);
        mr.update(tmp1, index);
        int pos = 0;
        for(int i = 0; i < head.size(); i++)
            if(head[i].id == index) { head[i].len = tmp1.len; pos = i; break; }
        head.insert(head.begin() + pos + 1, {tmp1.nxt, tmp2.dat[0], tmp2.len});
    }
    void merge(int index, int nxt) {
        Block tmp1 = Block(), tmp2 = Block(); 
        mr.read(tmp1, index), mr.read(tmp2, nxt);
        int len = tmp1.len + tmp2.len;
        for(int i = tmp1.len; i < len; i++)
            tmp1.dat[i] = tmp2.dat[i - tmp1.len];
        tmp1.len = len, tmp1.nxt = tmp2.nxt;
        for(auto &x : head) if(x.id == index){ x = {index, tmp1.dat[0], tmp1.len}; break; }
        for(int i = 0; i < head.size(); i++)
            if(head[i].id == nxt) { head.erase(head.begin() + i); break; }
        mr.update(tmp1, index);
        mr.Delete(nxt);
    }
    void ins(int index, node v) {
        Block tmp1 = Block();
        mr.read(tmp1, index);
        int p = std::lower_bound(tmp1.dat, tmp1.dat + tmp1.len, v) - tmp1.dat;
        std::copy_backward(tmp1.dat + p, tmp1.dat + tmp1.len, tmp1.dat + tmp1.len + 1);
        tmp1.dat[p] = v, tmp1.len++;
        mr.update(tmp1, index);
        for(auto &x : head)
            if(x.id == index) {
                x = {index, tmp1.dat[0], tmp1.len};
                break;
            }
        if(tmp1.len > N) split(index);
    }
    //remember to check empty block
    void del(int index, node v) {
        Block tmp1 = Block();
        mr.read(tmp1, index);
        int p = std::lower_bound(tmp1.dat, tmp1.dat + tmp1.len, v) - tmp1.dat;
        if(p == tmp1.len || tmp1.dat[p] != v) return;
        std::copy(tmp1.dat + p + 1, tmp1.dat + tmp1.len, tmp1.dat + p);
        tmp1.len--;
        mr.update(tmp1, index);
        for(auto &x : head)
            if(x.id == index) {
                x = {index, tmp1.dat[0], tmp1.len};
                break;
            }
    }
    std::vector<T2> find(int index, T1 key) {
        std::vector<T2> vc;
        Block tmp1 = Block();
        mr.read(tmp1, index);
        for(int i = 0; i < tmp1.len; i++)
            if(tmp1.dat[i].key == key) vc.push_back(tmp1.dat[i].val);
        return vc;
    }
    void ins(T1 key, T2 val) {
        mr.open();
        int lst = fir;
        node v = node(key, val);
        for(auto x : head) {
            if(!x.len) continue;
            else {
                if(v < x.hd) break;
                else lst = x.id;
            }
        }
        ins(lst, v);
        mr.close();
    }
    void del(T1 key, T2 val) {
        mr.open();
        int lst = fir;
        node v = node(key, val);
        for(auto x : head) {
            if(!x.len) continue;
            else {
                if(v < x.hd) break;
                else lst = x.id;
            }
        }
        del(lst, v);
        mr.close();
    }
    std::vector<T2> find(T1 key) {
        mr.open();
        int s = -1, t1 = -1, t2 = -1;
        std::vector<T2> res, rs;
        for(int i = 0; i < head.size(); i++) {
            if(!head[i].len) continue;
            else {
                if(key < head[i].hd.key) break;
                if(key == head[i].hd.key) {
                    if(t1 == -1) t1 = i;
                    t2 = i;
                }
                else s = i;
            }
        }
        if(s != -1) {
            rs = find(head[s].id, key);
            for(auto x : rs) res.push_back(x);
        }
        if(t1 != -1) {
            for(int t = t1; t <= t2; t++) {
                rs = find(head[t].id, key);
                for(auto x : rs) res.push_back(x);
            }
        }
        mr.close();
        return res;
    }
    void modify(T1 key, T2 val) {
        mr.open();
        int s = -1, t1 = -1, t2 = -1;
        std::vector<T2> res, rs;
        for(int i = 0; i < head.size(); i++) {
            if(!head[i].len) continue;
            else {
                if(key < head[i].hd.key) break;
                if(key == head[i].hd.key) {
                    if(t1 == -1) t1 = i;
                    t2 = i;
                }
                else s = i;
            }
        }
        if(s != -1) {
            rs = find(head[s].id, key);
            for(auto x : rs) res.push_back(x);
        }
        if(t1 != -1) {
            for(int t = t1; t <= t2; t++) {
                rs = find(head[t].id, key);
                for(auto x : rs) res.push_back(x);
            }
        }
        mr.close();
        if(!res.size()) return;
        del(key, res.front());
        ins(key, val);
    }
};
#endif // BLOCK_LIST_HPP