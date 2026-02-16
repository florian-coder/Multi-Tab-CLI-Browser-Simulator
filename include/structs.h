/*Susai Florian - 322 CA*/
#ifndef STRUCTS_H
#define STRUCTS_H

// pagina web
struct page {
    int id;
    char url[50];
    char *description;
};

// node pt dll
typedef struct dll_node dll_node;
struct dll_node {
    void* data;
    dll_node* next;
    dll_node* prev;
};

// lista dublu inalntuita cu santinela
typedef struct dll_list dll_list;
struct dll_list {
    dll_node *sentinel;
};

dll_list *create_dll();
dll_node *create_node();
void dll_insert_end(dll_node *node, dll_node *new_node);
void dll_remove_node(dll_node *node);

// structura de stiva pt forward si backward
typedef struct stack_t stack;
struct stack_t {
    dll_list stack;
};

// structura unui tab
struct tab {
    int id;
    struct page *currentPage;
    stack *backwardStack;
    stack *forwardStack;
};

// browserul
typedef struct browser browser;
struct browser {
    struct tab *current;
    dll_list *tabs;
};

// functii pt a folosi structurile de date
stack *create_stack();
int push(stack *s, void *data);
void *pop(stack *s);
int is_empty(stack *s);
void destroy_stack(stack *s, void (*free_data)(void *));

// functii pt a crea si a distruge (elibera mem) din browser
browser *create_browser();
void destroy_browser(browser *b);

#endif