//GPT-4o-mini DATASET v1.0 Category: Ebook reader ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>

#define MAX_LINE_LENGTH 256
#define MAX_BOOK_LINES 1000

void clear_screen() {
    const char *clear_command = "clear";
    system(clear_command);
}

void read_book(const char *filename, char book_lines[MAX_BOOK_LINES][MAX_LINE_LENGTH], int *line_count) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        perror("Could not open file");
        exit(EXIT_FAILURE);
    }

    int i = 0;
    while (i < MAX_BOOK_LINES && fgets(book_lines[i], MAX_LINE_LENGTH, file)) {
        // Remove trailing newline character
        book_lines[i][strcspn(book_lines[i], "\n")] = 0;
        i++;
    }
    *line_count = i;

    fclose(file);
}

void display_line(char line[], int line_number) {
    printf("%d: %s\n", line_number, line);
}

void read_and_display_book(char book_lines[MAX_BOOK_LINES][MAX_LINE_LENGTH], int line_count) {
    int current_line = 0;
    char command;

    while (current_line < line_count) {
        clear_screen();
        printf("=== E-Book Reader ===\n");
        printf("Current Line: %d of %d\n", current_line + 1, line_count);
        display_line(book_lines[current_line], current_line + 1);
        printf("\nCommands: n (next), p (previous), e (exit)\n");
        command = getchar();

        // Consume any newline character left in the buffer
        while (getchar() != '\n');

        switch (command) {
            case 'n':
                if (current_line < line_count - 1) {
                    current_line++;
                } else {
                    printf("You've reached the end of the book.\n");
                    getchar(); // Wait for user input
                }
                break;
            case 'p':
                if (current_line > 0) {
                    current_line--;
                } else {
                    printf("You're at the start of the book.\n");
                    getchar(); // Wait for user input
                }
                break;
            case 'e':
                printf("Exiting the e-book reader. Goodbye!\n");
                exit(EXIT_SUCCESS);
            default:
                printf("Invalid command! Please try again.\n");
                getchar(); // Wait for user input
                break;
        }
    }
}

int main() {
    char filename[100];
    char book_lines[MAX_BOOK_LINES][MAX_LINE_LENGTH];
    int line_count = 0;

    printf("Welcome to the E-Book Reader!\n");
    printf("Please enter the filename (with .txt extension) of the book you wish to read: ");
    scanf("%99s", filename);
    // Consume any newline character left in the buffer
    while (getchar() != '\n');

    read_book(filename, book_lines, &line_count);
    read_and_display_book(book_lines, line_count);

    return 0;
}