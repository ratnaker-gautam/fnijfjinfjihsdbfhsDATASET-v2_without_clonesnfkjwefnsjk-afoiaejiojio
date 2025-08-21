//MISTRAL-7B DATASET v1.0 Category: Ebook reader ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define MAX_PAGE_SIZE 2048
#define NUM_PAGES 10

typedef struct Page {
    char content[MAX_PAGE_SIZE];
} Page;

typedef struct eBook {
    Page pages[NUM_PAGES];
    int current_page;
} eBook;

void load_ebook(eBook* ebook, const char* filename);
void display_page(const eBook* ebook);
void next_page(eBook* ebook);

int main(int argc, char* argv[]) {
    if (argc != 2) {
        printf("Usage: %s <ebook_filename>\n", argv[0]);
        return 1;
    }

    eBook ebook;
    memset(&ebook, 0, sizeof(ebook));
    load_ebook(&ebook, argv[1]);

    while (1) {
        display_page(&ebook);
        next_page(&ebook);
    }

    return 0;
}

void load_ebook(eBook* ebook, const char* filename) {
    FILE* file = fopen(filename, "r");
    if (!file) {
        perror("Error opening file");
        return;
    }

    char line[MAX_PAGE_SIZE];
    int page_index = 0;
    while (fgets(line, MAX_PAGE_SIZE, file)) {
        strcpy(ebook->pages[page_index].content, line);
        page_index++;

        if (page_index >= NUM_PAGES) {
            break;
        }
    }

    fclose(file);
    ebook->current_page = 0;
}

void display_page(const eBook* ebook) {
    printf("\nPage %d:\n%s", ebook->current_page + 1, ebook->pages[ebook->current_page].content);
}

void next_page(eBook* ebook) {
    ebook->current_page++;

    if (ebook->current_page >= NUM_PAGES) {
        ebook->current_page = 0;
    }
}