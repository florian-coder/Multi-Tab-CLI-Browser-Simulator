/*Susai Florian - 322 CA*/
#include "structs.h"
#include "commands.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main() {
    // input and output files
    FILE *in = fopen("tema1.in", "r");
    FILE *out = fopen("tema1.out", "w");

    // variable declarations
    // id is used when reading commands that need an id parameter
    // next_id tracks the id of the last created tab
    int page_num, cmd_num, id, next_id = 1;
    char command[50], buffer[256];

    // number of pages to read
    fscanf(in, "%d\n", &page_num);

    // allocate space for the web pages
    struct page *pages = malloc(page_num * sizeof(struct page));

    // call the function to create the browser
    browser *br = create_browser();

    // read the pages from the file
    for (int i = 0; i < page_num; i++) {
        // read the id and url
        fscanf(in, "%d\n", &pages[i].id);
        fgets(pages[i].url, sizeof(pages[i].url), in);

        // read the description into the buffer
        fgets(buffer, sizeof(buffer), in);
        pages[i].description = malloc(strlen(buffer) + 1);

        // copy the buffer content (description) into the page description
        if (pages[i].description)
            strcpy(pages[i].description, buffer);
    }

    // read the number of commands
    fscanf(in, "%d\n", &cmd_num);
    // read each command
    for (int i = 0; i < cmd_num; i++) {
        fscanf(in, "%s", command);
        if (strcmp(command, "NEW_TAB") == 0) {
            new_tab(br, &next_id);
        } else if (strcmp(command, "CLOSE") == 0) {
            close_tab(br, out);
        } else if (strcmp(command, "OPEN") == 0) {
            fscanf(in, "%d", &id);
            open_tab(br, id, out);
        } else if (strcmp(command, "NEXT") == 0) {
            next_tab(br);
        } else if (strcmp(command, "PREV") == 0) {
            prev_tab(br);
        } else if (strcmp(command, "PAGE") == 0) {
            fscanf(in, "%d", &id);
            page(br, id, pages, page_num, out);
        } else if (strcmp(command, "BACKWARD") == 0) {
            backward(br, out);
        } else if (strcmp(command, "FORWARD") == 0) {
            forward(br, out);
        } else if (strcmp(command, "PRINT_HISTORY") == 0) {
            fscanf(in, "%d", &id);
            print_history(br, id, out);
        } else if (strcmp(command, "PRINT") == 0) {
            print_browser(br, out);
        }
    }

    // free everything stored in the browser
    // free the descriptions
    for (int i = 0; i < page_num; i++) {
        free(pages[i].description);
    }

    // free the pages
    free(pages);

    // free the browser memory
    destroy_browser(br);

    // close the input and output files
    fclose(in);
    fclose(out);
    return 0;
}
