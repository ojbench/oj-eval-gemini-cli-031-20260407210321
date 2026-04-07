#ifndef PYLIST_H
#define PYLIST_H

#include <iostream>
#include <memory>
#include <vector>

class Node;

class pylist {
public:
    std::shared_ptr<Node> ptr;

    pylist();
    pylist(int v);
    pylist(const pylist &other);
    pylist &operator=(const pylist &other);
    
    void append(const pylist &x);
    pylist pop();
    pylist &operator[](size_t i);
    
    operator int() const;
    friend std::ostream &operator<<(std::ostream &os, const pylist &ls);
};

struct Node {
    bool is_list;
    int val;
    std::vector<pylist> list;
    
    Node(int v) : is_list(false), val(v) {}
    Node() : is_list(true), val(0) {}
};

inline pylist::pylist() : ptr(std::make_shared<Node>()) {}
inline pylist::pylist(int v) : ptr(std::make_shared<Node>(v)) {}
inline pylist::pylist(const pylist &other) : ptr(other.ptr) {}
inline pylist &pylist::operator=(const pylist &other) {
    ptr = other.ptr;
    return *this;
}

inline void pylist::append(const pylist &x) {
    if (ptr->is_list) {
        ptr->list.push_back(x);
    }
}

inline pylist pylist::pop() {
    if (ptr->is_list && !ptr->list.empty()) {
        pylist back = ptr->list.back();
        ptr->list.pop_back();
        return back;
    }
    return pylist();
}

inline pylist &pylist::operator[](size_t i) {
    return ptr->list[i];
}

inline pylist::operator int() const {
    return ptr->val;
}

inline void print_helper(std::ostream &os, const pylist &ls, std::vector<Node*> &visited) {
    if (!ls.ptr->is_list) {
        os << ls.ptr->val;
    } else {
        bool found = false;
        for (auto p : visited) {
            if (p == ls.ptr.get()) {
                found = true;
                break;
            }
        }
        if (found) {
            os << "[...]";
        } else {
            visited.push_back(ls.ptr.get());
            os << "[";
            for (size_t i = 0; i < ls.ptr->list.size(); ++i) {
                if (i > 0) os << ", ";
                print_helper(os, ls.ptr->list[i], visited);
            }
            os << "]";
            visited.pop_back();
        }
    }
}

inline std::ostream &operator<<(std::ostream &os, const pylist &ls) {
    std::vector<Node*> visited;
    print_helper(os, ls, visited);
    return os;
}

#endif //PYLIST_H
