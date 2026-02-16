/*Susai Florian - 322 CA*/
#include "commands.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// find the node whose tab has the requested id in the tabs list
static dll_node* find_tab_node(browser *b, int tab_id) {
    if (!b || !b->tabs)
        return NULL;
    dll_node *node = b->tabs->sentinel->next;
    while (node != b->tabs->sentinel) {
        struct tab *t = (struct tab *) node->data;
        if (t->id == tab_id)
            return node;
        node = node->next;
    }
    return NULL;
}

// initialize a new tab
void new_tab(browser *b, int *next_id) {
    if (!b || !next_id)
        return;

    // allocate memory for a new tab
    struct tab *newTab = malloc(sizeof(struct tab));
    if (!newTab)
        return;
    
    // store the new id
    newTab->id = (*next_id)++;
    
    // allocate space for a page inside the tab
    newTab->currentPage = malloc(sizeof(struct page));

    // if page allocation fails, free the tab
    if (!newTab->currentPage) {
        free(newTab);
        return;
    }

    // the default page id inside the tab is 0
    newTab->currentPage->id = 0;

    // the default page url inside the tab is UPB ACS
    strcpy(newTab->currentPage->url, "https://acs.pub.ro/");

    // the default page description inside the tab is Computer Science
    newTab->currentPage->description = malloc(strlen("Computer Science") + 1);
    if (newTab->currentPage->description)
        strcpy(newTab->currentPage->description, "Computer Science");

    // create stacks to move to previous or next links in the tab
    newTab->backwardStack = create_stack();
    newTab->forwardStack = create_stack();

    // create a new node in the doubly linked list that holds the tab
    dll_node *new_node = create_node();

    // if allocation fails, free everything allocated so far
    if (!new_node) {
        free(newTab->currentPage->description);
        free(newTab->currentPage);
        free(newTab);
        return;
    }

    // set the new node to hold newTab
    new_node->data = newTab;

    // insert the new node at the end of the browser's tabs list
    dll_insert_end(b->tabs->sentinel, new_node);

    // move focus to the newest tab
    b->current = newTab;
}


void close_tab(browser *b, FILE *out) {
    if (!b || !b->current)
        return;

    // cannot close the initial tab; print an error message
    if (b->current->id == 0) {
        fprintf(out, "403 Forbidden\n");
        return;
    }
    
    // find the tab in the tabs list
    dll_node *node = find_tab_node(b, b->current->id);
    if (!node)
        return;

    // check whether the current node is the sentinel
    // if it is, the current node becomes the next one
    dll_node *new_current_node = node->prev;
    if (new_current_node == b->tabs->sentinel)
        new_current_node = node->next;

    // set the current tab to the found node
    b->current = (struct tab *) new_current_node->data;

    // free memory for the tab being closed
    struct tab *to_close = (struct tab *) node->data;
    if (to_close->currentPage) {
        free(to_close->currentPage->description);
        free(to_close->currentPage);
    }

    // free the stacks used by that tab
    destroy_stack(to_close->backwardStack, free_page);
    destroy_stack(to_close->forwardStack, free_page);
    free(to_close);

    // remove the node from the tabs list
    dll_remove_node(node);
}

void open_tab(browser *b, int tab_id, FILE *out) {
    if (!b)
        return;

    // find the node holding the tab with the desired id
    dll_node *node = find_tab_node(b, tab_id);

    // if the node is NULL (no tab with that id exists)
    if (!node) {
        fprintf(out, "403 Forbidden\n");
        return;
    }

    // set the current tab to the found one
    b->current = (struct tab *) node->data;
}

void print_browser(browser *b, FILE *out) {
    // verify that the tabs list and the current tab are initialized
    if (!b || !b->tabs || !b->current)
        return;

    // start node and traversal node
    dll_node *start = NULL;
    dll_node *node = b->tabs->sentinel->next;

    // traverse the browser tabs to find the node containing the current tab
    while (node != b->tabs->sentinel) {
        if (node->data == b->current) {
            start = node;
            break;
        }
        node = node->next;
    }

    // exit if we cannot find it
    if (!start)
        return;

    // start printing from the current tab
    dll_node *current = start;
    fprintf(out, "%d", ((struct tab *) current->data)->id);
    current = current->next;
    if (current == b->tabs->sentinel)
        current = current->next;

    // perform circular traversal
    while (current != start) {
        fprintf(out, " %d", ((struct tab *) current->data)->id);
        current = current->next;
        if (current == b->tabs->sentinel)
            current = current->next;
    }
    fprintf(out, "\n");

    // print the current page description from the tab
    if (b->current->currentPage && b->current->currentPage->description)
        fprintf(out, "%s\n", b->current->currentPage->description);
}

void next_tab(browser *b) {
    if (!b || !b->tabs || !b->current)
        return;
    
    // find the current node (tab)
    dll_node *node = b->tabs->sentinel->next;
    while (node != b->tabs->sentinel) {
        if (node->data == b->current)
            break;
        node = node->next;
    }
    // return if not found
    if (node == b->tabs->sentinel)
        return;
    
    // next node
    dll_node *next_node = node->next;

    // if we reach the sentinel, skip over it
    if (next_node == b->tabs->sentinel)
        next_node = next_node->next;
    
    b->current = (struct tab *) next_node->data;
}

void prev_tab(browser *b) {
    if (!b || !b->tabs || !b->current)
        return;
    
    // find the current node (tab)
    dll_node *node = b->tabs->sentinel->next;
    while (node != b->tabs->sentinel) {
        if (node->data == b->current)
            break;
        node = node->next;
    }
    // return if not found
    if (node == b->tabs->sentinel)
        return;
    
    // previous node
    dll_node *prev_node = node->prev;

    // if the previous node is the sentinel, skip it
    if (prev_node == b->tabs->sentinel)
        prev_node = prev_node->prev;
    
    b->current = (struct tab *) prev_node->data;
}

void page(browser *b, int page_id, struct page *pages, int page_count, FILE *out) {
    if (!b || !b->current)
        return;

    // search for the page in the pages array
    struct page *target = NULL;
    for (int i = 0; i < page_count; i++) {
        if (pages[i].id == page_id) {
            target = &pages[i];
            break;
        }
    }

    // if not found, the page does not exist; print an error
    if (!target) {
        fprintf(out, "403 Forbidden\n");
        return;
    }

    // allocate a copy of the current page for the BACKWARD stack
    struct page *copy = NULL;
    if (b->current->currentPage) {
        copy = malloc(sizeof(struct page));
        if (!copy)
            return;

        copy->id = b->current->currentPage->id;
        strncpy(copy->url, b->current->currentPage->url, sizeof(copy->url));
        copy->url[sizeof(copy->url) - 1] = '\0';

        copy->description = malloc(strlen(b->current->currentPage->description) + 1);
        if (!copy->description) {
            free(copy);
            return;
        }
        strcpy(copy->description, b->current->currentPage->description);
    }

    // clear the FORWARD stack
    while (!is_empty(b->current->forwardStack)) {
        struct page *p = pop(b->current->forwardStack);
        if (p) {
            free(p->description);
            free(p);
        }
    }

    // allocate the new page
    struct page *new_page = malloc(sizeof(struct page));
    if (!new_page) {
        if (copy) {
            free(copy->description);
            free(copy);
        }
        return;
    }

    new_page->id = target->id;
    strncpy(new_page->url, target->url, sizeof(new_page->url));
    new_page->url[sizeof(new_page->url) - 1] = '\0';

    new_page->description = malloc(strlen(target->description) + 1);

    // if allocation fails, free already allocated resources
    if (!new_page->description) {
        free(new_page);
        if (copy) {
            free(copy->description);
            free(copy);
        }
        return;
    }
    strcpy(new_page->description, target->description);

    // if allocation succeeds, push the copy onto BACKWARD
    if (copy) {
        push(b->current->backwardStack, copy);
        // do not free copy because ownership was transferred
    }

    // free the current page
    if (b->current->currentPage) {
        free(b->current->currentPage->description);
        free(b->current->currentPage);
    }

    b->current->currentPage = new_page;
}

void print_history(browser *b, int tab_id, FILE *out) {
    if (!b)
        return;

    dll_node *node = find_tab_node(b, tab_id);
    if (!node) {
        fprintf(out, "403 Forbidden\n");
        return;
    }

    struct tab *t = (struct tab *) node->data;

    // FORWARD display: from oldest to newest
    dll_node *fnode = t->forwardStack->stack.sentinel->prev;
    while (fnode != t->forwardStack->stack.sentinel) {
        struct page *pg = (struct page *) fnode->data;
        fprintf(out, "%s\n", pg->url);
        fnode = fnode->prev;
    }

    // print the current page
    if (t->currentPage)
        fprintf(out, "%s\n", t->currentPage->url);

    // BACKWARD display: from newest to oldest
    dll_node *bnode = t->backwardStack->stack.sentinel->next;
    while (bnode != t->backwardStack->stack.sentinel) {
        struct page *pg = (struct page *) bnode->data;
        fprintf(out, "%s\n", pg->url);
        bnode = bnode->next;
    }
}

void backward(browser *b, FILE *out) {
    if (!b || !b->current)
        return;
    // check if the backward stack is empty
    if (is_empty(b->current->backwardStack)) {
        fprintf(out, "403 Forbidden\n");
        return;
    }
    
    // move the current page to the forward stack
    push(b->current->forwardStack, b->current->currentPage);
    
    // pop the last page from the backward stack
    void *data = pop(b->current->backwardStack);

    // set it as the current page
    if (data) {
        b->current->currentPage = (struct page *) data;
    }
}

void forward(browser *b, FILE *out) {
    if (!b || !b->current)
        return;
      // check if the forward stack is empty
    if (is_empty(b->current->forwardStack)) {
        fprintf(out, "403 Forbidden\n");
        return;
    }
    
    // move the current page to the backward stack
    push(b->current->backwardStack, b->current->currentPage);
    
    // pop the last page from the forward stack
    void *data = pop(b->current->forwardStack);

    // set it as the current page
    if (data) {
        b->current->currentPage = (struct page *) data;
    }
}

// free memory for a page
void free_page(void *data) {
    if (!data)
        return;
    struct page *p = (struct page *) data;
    free(p->description);
    free(p);
}

// free memory for the entire browser
void destroy_browser(browser *b) {
    if (!b)
        return;
    // start from the node after the sentinel
    dll_node *node = b->tabs->sentinel->next;

    // traverse the dll (tabs list)
    while (node != b->tabs->sentinel) {
        dll_node *next = node->next;
        // free memory from the current tab
        struct tab *t = (struct tab *) node->data;
        if (t) {
            if (t->currentPage) {
                free(t->currentPage->description);
                free(t->currentPage);
            }
            // destroy the stacks for the tab
            destroy_stack(t->backwardStack, free_page);
            destroy_stack(t->forwardStack, free_page);
            free(t);
        }
        free(node);
        node = next;
    }
    free(b->tabs->sentinel->data);
    free(b->tabs->sentinel);
    free(b->tabs);
    free(b);
}
