//GEMINI-pro DATASET v1.0 Category: Ebook reader ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Structure to represent an e-book page
typedef struct {
    int page_num;
    char *text;
} page;

// Function to create a new e-book page
page *new_page(int page_num, char *text) {
    page *new_page = malloc(sizeof(page));
    new_page->page_num = page_num;
    new_page->text = strdup(text);
    return new_page;
}

// Function to read an e-book from a file
page **read_ebook(char *filename, int *num_pages) {
    // Open the file
    FILE *fp = fopen(filename, "r");
    if (fp == NULL) {
        fprintf(stderr, "Error opening file %s\n", filename);
        return NULL;
    }

    // Get the number of pages in the file
    int num_lines = 0;
    char line[1024];
    while (fgets(line, sizeof(line), fp)) {
        num_lines++;
    }
    *num_pages = num_lines;

    // Allocate memory for the pages
    page **pages = malloc(sizeof(page *) * num_lines);

    // Read the pages from the file
    int page_num = 0;
    fseek(fp, 0, SEEK_SET);  // Reset the file pointer to the beginning of the file
    while (fgets(line, sizeof(line), fp)) {
        pages[page_num] = new_page(page_num, line);
        page_num++;
    }

    // Close the file
    fclose(fp);

    return pages;
}

// Function to print an e-book page
void print_page(page *page) {
    printf("Page %d: %s\n", page->page_num, page->text);
}

// Function to free an e-book page
void free_page(page *page) {
    free(page->text);
    free(page);
}

// Function to free an e-book
void free_ebook(page **pages, int num_pages) {
    for (int i = 0; i < num_pages; i++) {
        free_page(pages[i]);
    }
    free(pages);
}

// Main function
int main(int argc, char **argv) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    // Read the e-book from the file
    int num_pages;
    page **pages = read_ebook(argv[1], &num_pages);
    if (pages == NULL) {
        return 1;
    }

    // Print the e-book
    for (int i = 0; i < num_pages; i++) {
        print_page(pages[i]);
    }

    // Free the e-book
    free_ebook(pages, num_pages);

    return 0;
}