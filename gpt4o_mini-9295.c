//GPT-4o-mini DATASET v1.0 Category: Ebook reader ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define PAGE_SIZE 50
#define MAX_LINE_LENGTH 256

void display_page(FILE *file, int *current_line) {
    char line[MAX_LINE_LENGTH];

    // Clear the console (optional, for better readability)
    printf("\033[H\033[J"); 

    // Display a page of text
    for (int i = 0; i < PAGE_SIZE; i++) {
        // Check if we reached the end of the file
        if (fgets(line, sizeof(line), file) == NULL) {
            break;
        }
        printf("%s", line);
        (*current_line)++;
    }

    if (*current_line == 0) {
        printf("The ebook is empty.\n");
    } else {
        printf("\nPress 'n' for next page, 'p' for previous page, 'q' to quit.\n");
    }
}

void navigate_ebook(const char *filename) {
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        perror("Error opening file");
        return;
    }

    char command;
    int current_line = 0;
    int total_lines = 0;
    
    // Count total lines in file
    while (fgetc(file) != EOF) {
        if (fgetc(file) == '\n') {
            total_lines++;
        }
    }
  
    rewind(file); // Start from the beginning

    while (1) {
        display_page(file, &current_line);
        
        if (current_line >= total_lines) {
            printf("You've reached the end of the ebook.\n");
            break;
        }

        command = getchar();
        while (getchar() != '\n'); // Clear the input buffer

        switch (command) {
            case 'n':
                if (current_line < total_lines) {
                    continue; // Move to next page
                }
                break;
            case 'p':
                if (current_line > PAGE_SIZE) {
                    current_line -= PAGE_SIZE * 2; // Step back two pages
                    if (current_line < 0) {
                        current_line = 0; // Stay at page 0 if below
                    }
                    // Rewind file if we need to go back in pages
                    rewind(file);
                    for (int i = 0; i < current_line; ++i) {
                        fgets(NULL, 1, file); // Just moving the pointer
                    }
                    continue; // Redo the display with the new position
                }
                break;
            case 'q':
                fclose(file);
                printf("Exiting ebook reader. Goodbye!\n");
                return;
            default:
                printf("Invalid command! Use 'n', 'p' or 'q'.\n");
                break;
        }
    }

    fclose(file);
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <ebook_filename>\n", argv[0]);
        return 1;
    }

    navigate_ebook(argv[1]);
    return 0;
}