/*Susai Florian - 322 CA*/
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include "structs.h"

// function to create a doubly linked list with a sentinel
dll_list *create_dll() {
    // allocate the list in memory
    dll_list *list = malloc(sizeof(dll_list));
    if (!list)
        return NULL;

    // allocate the sentinel
    dll_node *sentinel = malloc(sizeof(dll_node));
    if (!sentinel) {
        free(list);
        return NULL;
    }

    sentinel->data = NULL;
    sentinel->next = sentinel;
    sentinel->prev = sentinel;
    list->sentinel = sentinel;
    return list;
}

// create a new empty node
dll_node *create_node() {
    dll_node *node = malloc(sizeof(dll_node));
    if (!node)
        return NULL;
    node->data = NULL;
    node->next = NULL;
    node->prev = NULL;
    return node;
}

// insert at the end of the list
void dll_insert_end(dll_node *sentinel, dll_node *new_node) {
    if (!sentinel || !new_node)
        return;
    new_node->next = sentinel;
    new_node->prev = sentinel->prev;
    sentinel->prev->next = new_node;
    sentinel->prev = new_node;
}

// remove a node from the dll and free memory
void dll_remove_node(dll_node *node) {
    if (!node)
        return;
    node->prev->next = node->next;
    node->next->prev = node->prev;
    free(node);
}

// function to create a stack with a sentinel
stack *create_stack() {
    stack *s = malloc(sizeof(stack));
    if (!s)
        return NULL;
    s->stack.sentinel = malloc(sizeof(dll_node));
    if (!s->stack.sentinel) {
        free(s);
        return NULL;
    }
    s->stack.sentinel->data = NULL;
    s->stack.sentinel->next = s->stack.sentinel;
    s->stack.sentinel->prev = s->stack.sentinel;
    return s;
}

// function to push onto the stack
int push(stack *s, void *data) {
    if (!s)
        return -1;
    dll_node *node = create_node();
    if (!node)
        return -1;
    node->data = data;
    node->next = s->stack.sentinel->next;
    node->prev = s->stack.sentinel;
    s->stack.sentinel->next->prev = node;
    s->stack.sentinel->next = node;
    return 0;
}


// function to pop from the stack
void *pop(stack *s) {
    if (!s || is_empty(s))
        return NULL;
    // the first node after the sentinel is the top
    dll_node *node = s->stack.sentinel->next;
    void *data = node->data;
    s->stack.sentinel->next = node->next;
    node->next->prev = s->stack.sentinel;
    free(node);
    return data;
}

// check if the stack is empty
int is_empty(stack *s) {
    if (!s)
        return 1; // the stack is empty if the pointer is NULL
    if (s->stack.sentinel->next == s->stack.sentinel) {
        return 1; // the stack is empty
    } else {
        return 0; // the stack contains at least one element
    }
}

// destroy and free the stack
void destroy_stack(stack *s, void (*free_data)(void *)) {
    // check whether the stack exists
    if (!s)
        return;

    // start from the first node after the sentinel
    dll_node *current = s->stack.sentinel->next;

    // traverse the list until we return to the sentinel
    while (current != s->stack.sentinel) {
        // save the address of the next node
        dll_node *next = current->next;
        
        // check whether the free_data function pointer is not NULL
        // and whether the current node is not NULL
        // if both hold, free the current node
        if (free_data && current->data)
            free_data(current->data);
        free(current);
        current = next;
    }
    free(s->stack.sentinel);
    free(s);
}

browser *create_browser() {
    // allocate the browser structure
    browser *b = malloc(sizeof(browser));
    if (!b)
        return NULL;

    // create the tabs list with a sentinel
    b->tabs = create_dll();
    if (!b->tabs) {
        free(b);
        return NULL;
    }

    // create the first tab with id 0
    struct tab *initial_tab = malloc(sizeof(struct tab));
    if (!initial_tab) {
        free(b->tabs);
        free(b);
        return NULL;
    }
    initial_tab->id = 0;

    // allocate and initialize the default page
    initial_tab->currentPage = malloc(sizeof(struct page));
    if (!initial_tab->currentPage) {
        free(initial_tab);
        free(b->tabs);
        free(b);
        return NULL;
    }

    initial_tab->currentPage->id = 0;
    strcpy(initial_tab->currentPage->url, "https://acs.pub.ro/");

    // allocate the page description
    initial_tab->currentPage->description = malloc(strlen("Computer Science") + 1);
    if (!initial_tab->currentPage->description) {
        free(initial_tab->currentPage);
        free(initial_tab);
        free(b->tabs);
        free(b);
        return NULL;
    }
    strcpy(initial_tab->currentPage->description, "Computer Science");

    // create the stacks for the tab history
    initial_tab->backwardStack = create_stack();
    initial_tab->forwardStack = create_stack();

    // create a node in the tabs list and add the tab
    dll_node *node = create_node();
    if (!node) {
        free(initial_tab->currentPage->description);
        free(initial_tab->currentPage);
        free(initial_tab);
        free(b->tabs);
        free(b);
        return NULL;
    }
    node->data = initial_tab;
    dll_insert_end(b->tabs->sentinel, node);

    // set the default tab as the current tab
    b->current = initial_tab;

    // return the browser
    return b;
}
