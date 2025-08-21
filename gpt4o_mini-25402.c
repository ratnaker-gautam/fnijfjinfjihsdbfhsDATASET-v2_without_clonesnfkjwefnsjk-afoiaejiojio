//GPT-4o-mini DATASET v1.0 Category: Ebook reader ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define PAGE_SIZE 1024
#define MAX_PAGES 100
#define FILENAME "ebook.txt"

void display_page(const char *page_content) {
    printf("%s\n", page_content);
}

void read_ebook(const char *filename, char pages[MAX_PAGES][PAGE_SIZE], int *total_pages) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        perror("Could not open ebook file");
        exit(EXIT_FAILURE);
    }

    char buffer[PAGE_SIZE];
    int page_count = 0;

    while (fgets(buffer, sizeof(buffer), file) != NULL && page_count < MAX_PAGES) {
        strncpy(pages[page_count], buffer, PAGE_SIZE);
        page_count++;
    }
    fclose(file);
    *total_pages = page_count;
}

int main() {
    char pages[MAX_PAGES][PAGE_SIZE];
    int total_pages = 0;
    int current_page = 0;

    read_ebook(FILENAME, pages, &total_pages);

    char command[10];
    while (1) {
        printf("\n--- Ebook Reader ---\n");
        if (current_page >= 0 && current_page < total_pages) {
            display_page(pages[current_page]);
        } else {
            printf("No content available!\n");
            break;
        }
        
        printf("\nCommands: \n");
        printf("1. next    - Go to next page\n");
        printf("2. prev    - Go to previous page\n");
        printf("3. jump X  - Jump to page X\n");
        printf("4. exit    - Exit the reader\n");
        printf("Enter command: ");
        scanf("%s", command);

        if (strcmp(command, "next") == 0) {
            if (current_page < total_pages - 1) {
                current_page++;
            } else {
                printf("You are already on the last page.\n");
            }
        } else if (strcmp(command, "prev") == 0) {
            if (current_page > 0) {
                current_page--;
            } else {
                printf("You are already on the first page.\n");
            }
        } else if (strncmp(command, "jump", 4) == 0) {
            int page_to_jump;
            sscanf(command + 5, "%d", &page_to_jump);
            if (page_to_jump > 0 && page_to_jump <= total_pages) {
                current_page = page_to_jump - 1;  // Adjusting for zero-based index
            } else {
                printf("Invalid page number. Please enter a number between 1 and %d.\n", total_pages);
            }
        } else if (strcmp(command, "exit") == 0) {
            printf("Exiting the Ebook Reader. Goodbye!\n");
            break;
        } else {
            printf("Unknown command. Please try again.\n");
        }
    }

    return 0;
}