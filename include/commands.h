/*Susai Florian - 322 CA*/
#ifndef COMMANDS_H
#define COMMANDS_H
#include "structs.h"
#include <stdio.h> 

// comenzile apelate in main
void new_tab(browser *b, int *next_id);
void close_tab(browser *b, FILE *out);
void open_tab(browser *b, int tab_id, FILE *out);
void next_tab(browser *b);
void prev_tab(browser *b);
void page(browser *b, int page_id, struct page *pages, int page_count, FILE *out);
void free_page(void *data);
void backward(browser *b, FILE *out);
void forward(browser *b, FILE *out);
void print_browser(browser *b, FILE *out);
void print_history(browser *b, int tab_id, FILE *out);
void destroy_browser(browser *b);
#endif
