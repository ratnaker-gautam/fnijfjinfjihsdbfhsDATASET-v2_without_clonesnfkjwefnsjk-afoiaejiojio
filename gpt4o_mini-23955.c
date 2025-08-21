//GPT-4o-mini DATASET v1.0 Category: Ebook reader ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define PAGE_SIZE 10
#define MAX_BUFFER 256
#define MAX_LINES 1000

void display_page(char lines[MAX_LINES][MAX_BUFFER], int start_line, int lines_to_display) {
    for (int i = 0; i < lines_to_display; ++i) {
        if (start_line + i < MAX_LINES && strlen(lines[start_line + i]) > 0) {
            printf("%s", lines[start_line + i]);
        }
    }
}

void load_ebook(const char* filename, char lines[MAX_LINES][MAX_BUFFER]) {
    FILE* file = fopen(filename, "r");
    if (!file) {
        fprintf(stderr, "Could not open file %s\n", filename);
        exit(EXIT_FAILURE);
    }
    
    int line_count = 0;
    while (fgets(lines[line_count], MAX_BUFFER, file) && line_count < MAX_LINES) {
        line_count++;
    }
    fclose(file);
}

void search_word(char lines[MAX_LINES][MAX_BUFFER], const char* word) {
    int found = 0;
    printf("Searching for: %s\n", word);
    for (int i = 0; i < MAX_LINES && strlen(lines[i]) > 0; i++) {
        if (strstr(lines[i], word)) {
            printf("Found on line %d: %s", i + 1, lines[i]);
            found = 1;
        }
    }
    if (!found) {
        printf("Word '%s' not found in the eBook.\n", word);
    }
}

int main() {
    char lines[MAX_LINES][MAX_BUFFER] = {0};
    load_ebook("ebook.txt", lines);

    int current_line = 0;
    char command[20];
    
    while (1) {
        printf("\n--- Ebook Reader ---\n");
        printf("1. View Next Page\n");
        printf("2. View Previous Page\n");
        printf("3. Search Word\n");
        printf("4. Exit\n");
        printf("Enter your choice: ");
        
        fgets(command, sizeof(command), stdin);
        int choice = atoi(command);

        switch (choice) {
            case 1:  // View Next Page
                if (current_line < MAX_LINES) {
                    printf("\n--- Page %d ---\n", (current_line / PAGE_SIZE) + 1);
                    display_page(lines, current_line, PAGE_SIZE);
                    current_line += PAGE_SIZE;
                } else {
                    printf("End of the eBook.\n");
                }
                break;
                
            case 2:  // View Previous Page
                if (current_line - PAGE_SIZE >= 0) {
                    current_line -= PAGE_SIZE;
                    printf("\n--- Page %d ---\n", (current_line / PAGE_SIZE) + 1);
                    display_page(lines, current_line, PAGE_SIZE);
                } else {
                    printf("You are at the beginning of the eBook.\n");
                }
                break;
                
            case 3:  // Search Word
                printf("Enter the word to search: ");
                fgets(command, sizeof(command), stdin);
                command[strcspn(command, "\n")] = 0;  // Remove newline character
                search_word(lines, command);
                break;
                
            case 4:  // Exit
                printf("Exiting the reader. Goodbye!\n");
                exit(EXIT_SUCCESS);
                break;
                
            default:
                printf("Invalid choice. Please choose a valid option.\n");
        }
    }

    return 0;
}