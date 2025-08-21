//GPT-4o-mini DATASET v1.0 Category: Ebook reader ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 256
#define LINES_PER_PAGE 12

void display_page(FILE *file, int page_number) {
    char line[MAX_LINE_LENGTH];
    int line_count = 0;

    // Seek to the beginning of the file
    fseek(file, 0, SEEK_SET);

    // Skip lines until we reach the desired page
    while (line_count < page_number * LINES_PER_PAGE && fgets(line, sizeof(line), file) != NULL) {
        line_count++;
    }

    // Read and display lines for the current page
    for (int i = 0; i < LINES_PER_PAGE && fgets(line, sizeof(line), file) != NULL; i++) {
        printf("%s", line);
        line_count++;
    }
    
    printf("\nPage %d\n\n", page_number + 1);
}

void read_book(const char *filename) {
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        perror("Error opening file");
        return;
    }

    int page_number = 0;
    char command;
    int total_lines = 0;

    // Calculate total lines in file
    while (fgetc(file) != EOF) total_lines++;
    rewind(file);
    
    int total_pages = (total_lines / LINES_PER_PAGE) + (total_lines % LINES_PER_PAGE != 0);

    while (1) {
        printf("Commands: n (next), p (previous), q (quit)\n");
        
        display_page(file, page_number);
        
        // If the total pages are reached, reset to last page
        if(page_number >= total_pages - 1) {
            printf("You are at the last page.\n");
            printf("Press 'p' for previous page or 'q' to quit.\n");
        } else if (page_number == 0) {
            printf("You are at the first page.\n");
            printf("Press 'n' for next page or 'q' to quit.\n");
        } else {
            printf("Press 'n' for next page, 'p' for previous page, or 'q' to quit.\n");
        }

        command = getchar();
        getchar(); // Consume the newline character

        if (command == 'n') {
            if (page_number < total_pages - 1) page_number++;
            else printf("You are already on the last page.\n");
        } else if (command == 'p') {
            if (page_number > 0) page_number--;
            else printf("You are already on the first page.\n");
        } else if (command == 'q') {
            break;
        } else {
            printf("Invalid command. Please try again.\n");
        }
    }

    fclose(file);
    printf("Exiting the ebook reader. Goodbye!\n");
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <ebook.txt>\n", argv[0]);
        return EXIT_FAILURE;
    }

    read_book(argv[1]);
    return EXIT_SUCCESS;
}