//GPT-4o-mini DATASET v1.0 Category: Ebook reader ; Style: Ada Lovelace
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define PAGE_SIZE 1024
#define MAX_PAGES 100

typedef struct {
    char title[100];
    char author[100];
    char content[MAX_PAGES][PAGE_SIZE];
    int total_pages;
} Ebook;

void load_ebook(const char *filename, Ebook *ebook) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        perror("Could not open ebook file");
        exit(1);
    }
    fgets(ebook->title, sizeof(ebook->title), file);
    fgets(ebook->author, sizeof(ebook->author), file);
    ebook->total_pages = 0;

    while (fgets(ebook->content[ebook->total_pages], sizeof(ebook->content[ebook->total_pages]), file) != NULL) {
        ebook->total_pages++;
        if (ebook->total_pages >= MAX_PAGES) {
            break;
        }
    }
    fclose(file);
}

void display_page(const Ebook *ebook, int page) {
    if (page >= 0 && page < ebook->total_pages) {
        printf("\n--- Page %d of %d ---\n", page + 1, ebook->total_pages);
        printf("Title: %s", ebook->title);
        printf("Author: %s", ebook->author);
        printf("%s", ebook->content[page]);
    } else {
        printf("Invalid page number!\n");
    }
}

void navigate_ebook(const Ebook *ebook) {
    int current_page = 0;
    char choice;

    while (1) {
        display_page(ebook, current_page);
        printf("\nOptions: [n]ext, [p]revious, [e]xit: ");
        choice = getchar();
        getchar(); // To consume the newline character

        if (choice == 'n') {
            if (current_page < ebook->total_pages - 1) {
                current_page++;
            } else {
                printf("You are already at the last page.\n");
            }
        } else if (choice == 'p') {
            if (current_page > 0) {
                current_page--;
            } else {
                printf("You are already at the first page.\n");
            }
        } else if (choice == 'e') {
            printf("Exiting the ebook reader...\n");
            break;
        } else {
            printf("Invalid option! Please select again.\n");
        }
    }
}

int main() {
    Ebook myEbook;

    printf("Welcome to the Ebook Reader!\n");
    load_ebook("ebook.txt", &myEbook);
    navigate_ebook(&myEbook);

    return 0;
}