#include "FastList.h"

using list_node = FastList::list_node;

FastList::FastList(int num) {
    head = new list_node{num};
}

FastList::~FastList() {
    FastList::free_linked_list(head);
};

void FastList::free_linked_list(list_node*& listNode) {
    if(listNode == NULL) {
        return;
    }
    list_node * current = listNode;
    list_node * following;
    while(current != NULL){
        following = current->next;
        delete current;
        current = following;
    }
}

//void init_linked_list(linked_list_t * list, int val) {
//    if (list->first == NULL) {
//        list->first = (struct linked_list_node_s*) malloc(sizeof(linked_list_node_t));
//        if (list->first == NULL) {
//            perror("Malloc fault");
//            exit(3);
//        }
//        list->first->value = val;
//        list->first->next = NULL;
//    }
//    else {
//        perror("list already initialized");
//        return;
//    }
//}

void FastList::append_to_list(int num) {
    if (head == NULL) {
        head = new list_node{num};
        return;
    }
    list_node * node = head;
    while(node->next != NULL) {
        node = node->next;
    }
    node->next = new list_node {num};
}

void FastList::append_to_start_list(int num) {
    if (head == NULL) {
        head = new list_node{num};
        return;
    }
    list_node * newnode = new list_node {num, head};
    head = newnode;
}

int FastList::pop_from_start() {
    if(head == NULL) {
        throw std::length_error("List has 0 elements, cannot pop first");
    }
    list_node * node = head;
    int a = head->value;
    head = head->next;
    delete node;
    return a;
}

int FastList::pop_from_end() {
    if(head == NULL) {
        throw std::length_error("List has 0 elements, cannot pop last");
    }
    list_node * node = head;
    list_node * before;
    while(node->next != NULL) {
        before = node;
        node = node->next;
    }
    if (head == node) //the list only had 1 element
    {
        head = NULL;
    }
    else { //list had more than 1 element
        before->next = NULL;
    }
    int a = node->value;
    delete node;
    return a;
}

int FastList::list_length() const {
    if(head == NULL)
        return 0;
    int size = 0;
    list_node * node = head;
    while(node != NULL) {
        size++;
        node = node->next;
    }
    return size;
}

int FastList::get_first_element_of_list() const {
    if(head == NULL)
        throw std::length_error("List has 0 elements, cannot get first");
    return head->value;
}

int FastList::get_last_element_of_list() const {
    if(head == NULL)
        throw std::length_error("List has 0 elements, cannot get first");
    const list_node * node = head;
    while(node->next != NULL) {
        node = node->next;
    }
    return node->value;
}
