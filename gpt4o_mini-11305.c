//GPT-4o-mini DATASET v1.0 Category: Ebook reader ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define PAGE_SIZE 1024
#define MAX_PAGES 100

// Structure to store ebook information
typedef struct {
    char **pages;
    int total_pages;
} Ebook;

// Function to load an ebook from a text file
Ebook* load_ebook(const char *filename) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        fprintf(stderr, "Error: Could not open the file %s\n", filename);
        return NULL;
    }

    Ebook *ebook = malloc(sizeof(Ebook));
    if (!ebook) {
        fprintf(stderr, "Error: Memory allocation failed\n");
        fclose(file);
        return NULL;
    }

    ebook->pages = malloc(MAX_PAGES * sizeof(char*));
    if (!ebook->pages) {
        fprintf(stderr, "Error: Memory allocation for pages failed\n");
        free(ebook);
        fclose(file);
        return NULL;
    }

    ebook->total_pages = 0;

    char buffer[PAGE_SIZE];
    while (fgets(buffer, PAGE_SIZE, file) && ebook->total_pages < MAX_PAGES) {
        ebook->pages[ebook->total_pages] = strdup(buffer);
        if (!ebook->pages[ebook->total_pages]) {
            fprintf(stderr, "Error: Memory allocation for page content failed\n");
            for (int i = 0; i < ebook->total_pages; ++i) {
                free(ebook->pages[i]);
            }
            free(ebook->pages);
            free(ebook);
            fclose(file);
            return NULL;
        }
        ebook->total_pages++;
    }

    fclose(file);
    return ebook;
}

// Function to free ebook memory
void free_ebook(Ebook *ebook) {
    if (ebook) {
        for (int i = 0; i < ebook->total_pages; ++i) {
            free(ebook->pages[i]);
        }
        free(ebook->pages);
        free(ebook);
    }
}

// Function to display a page
void display_page(const char *page_content, int page_number) {
    printf("Page %d:\n", page_number + 1);
    printf("%s\n", page_content);
}

// Main function to run the ebook reader
int main() {
    const char *filename = "ebook.txt"; // Specify your ebook filename here
    Ebook *ebook = load_ebook(filename);
    
    if (!ebook) {
        return EXIT_FAILURE;
    }

    int current_page = 0;
    char command[10];

    while (1) {
        display_page(ebook->pages[current_page], current_page);
        printf("Enter 'n' for next page, 'p' for previous page, 'q' to quit: ");
        scanf("%s", command);

        if (strcmp(command, "n") == 0) {
            if (current_page < ebook->total_pages - 1) {
                current_page++;
            } else {
                printf("You are already on the last page!\n");
            }
        } else if (strcmp(command, "p") == 0) {
            if (current_page > 0) {
                current_page--;
            } else {
                printf("You are already on the first page!\n");
            }
        } else if (strcmp(command, "q") == 0) {
            break;
        } else {
            printf("Invalid command. Please try again.\n");
        }
    }

    free_ebook(ebook);
    return EXIT_SUCCESS;
}