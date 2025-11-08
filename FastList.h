#ifndef LINKEDLIST_H
#define LINKEDLIST_H

#include <cstdlib>
#include <cassert>
#include <iostream>

class FastList{
public:
    struct list_node {
        int value;
        list_node* next = nullptr;
    };
    list_node* head = nullptr;
    void free_linked_list(FastList::list_node*& listNode);
    using list_node = FastList::list_node;
    FastList() {};
    explicit FastList(int num);
    ~FastList();

    void append_to_list(int num);
    void append_to_start_list(int num);
    int pop_from_start();
    int pop_from_end();

    int list_length() const;
    int get_first_element_of_list() const;
    int get_last_element_of_list() const;

};

//typedef struct linked_list_node_s {
//    struct linked_list_node_s* next;
//    int value;
//} linked_list_node_t;
//
//typedef struct linked_list_s {
//    struct linked_list_node_s* first;
//} linked_list_t;

//void init_linked_list(linked_list_t * list, int val);

#endif //LINKEDLIST_H
