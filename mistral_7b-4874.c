//MISTRAL-7B DATASET v1.0 Category: Ebook reader ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#define MAX_PAGE_SIZE 50
#define MAX_LINES_PER_PAGE 25
#define MAX_FILE_SIZE (MAX_PAGE_SIZE * MAX_LINES_PER_PAGE)

typedef struct {
    int page_number;
    char content[MAX_PAGE_SIZE];
} Page;

void read_file(FILE *file, Page pages[], int *num_pages);
bool is_file_valid(char *filename);
void print_page(Page page);

int main(int argc, char *argv[]) {
    if (argc != 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    if (!is_file_valid(argv[1])) {
        printf("Error: File %s not found.\n", argv[1]);
        return 1;
    }

    FILE *file = fopen(argv[1], "r");
    if (file == NULL) {
        printf("Error: Failed to open file %s.\n", argv[1]);
        return 1;
    }

    Page pages[100];
    int num_pages = 0;
    read_file(file, pages, &num_pages);

    for (int i = 0; i < num_pages; i++) {
        print_page(pages[i]);
    }

    fclose(file);
    return 0;
}

void read_file(FILE *file, Page pages[], int *num_pages) {
    char line[MAX_LINES_PER_PAGE][MAX_PAGE_SIZE];
    int lines_read = 0;
    int page_index = 0;

    while (fgets(line[lines_read], sizeof(line[lines_read]), file) != NULL) {
        lines_read++;

        if (lines_read == MAX_LINES_PER_PAGE) {
            pages[page_index].page_number = page_index + 1;
            strncpy(pages[page_index].content, line[0], MAX_PAGE_SIZE - 1);
            page_index++;
            lines_read = 0;
        } else {
            strcat(pages[page_index].content, line[lines_read]);
            strcat(pages[page_index].content, "\n");
        }
    }

    if (lines_read > 0) {
        pages[page_index].page_number = page_index + 1;
        strncpy(pages[page_index].content, line[lines_read - 1], MAX_PAGE_SIZE - 1);
        (*num_pages)++;
    }
}

void print_page(Page page) {
    printf("\nPage %d:\n%s", page.page_number, page.content);
}

bool is_file_valid(char *filename) {
    FILE *file = fopen(filename, "r");
    if (file != NULL) {
        fclose(file);
        return true;
    }
    return false;
}