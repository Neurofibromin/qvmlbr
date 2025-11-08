#include "FastList.h"
#include "tests.h"

using list_node = FastList::list_node;

void test_append_to_linked_list(void) {
    srand(time(NULL));
    FastList list;
    for (int i = 0; i < 10; ++i) {
        list.append_to_list(rand()%30);
    }
    assert(list.list_length() == 10);
    printf("All tests for append_to_linked_list passed.\n");
}

void test_append_to_start(void) {
    srand(time(NULL));
    FastList list;
    for (int i = 0; i < 10; ++i) {
        list.append_to_start_list(rand()%30);
    }
    assert(list.list_length() == 10);
    printf("All tests for append_to_start passed.\n");
}

void test_pop_from_list(void) {
    srand(time(NULL));
    //start
    FastList list;
    for (int i = 0; i < 50; ++i) {
        list.append_to_list(rand()%30);
    }
    assert(list.list_length() == 50);
    while(list.head != NULL){
        list.pop_from_start();
    }
    //end
    FastList llst;
    assert(llst.list_length() == 0);
    for (int i = 0; i < 50; ++i) {
        llst.append_to_list(rand()%30);
    }
    assert(llst.list_length() == 50);
    while(llst.head != NULL){
        llst.pop_from_end();
    }
    printf("All tests for pop_from_linked_list passed.\n");
}