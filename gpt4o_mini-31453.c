//GPT-4o-mini DATASET v1.0 Category: Ebook reader ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINES 1000
#define BUFFER_SIZE 2048

// A simple structure to hold a line of text and its number
typedef struct {
    char text[BUFFER_SIZE];
    int line_number;
} Line;

// Function to load lines from a file into an array of Line structures
int load_file(const char *filename, Line lines[], int max_lines) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        fprintf(stderr, "Error: Could not open file %s\n", filename);
        return -1;
    }

    int count = 0;
    while (count < max_lines && fgets(lines[count].text, BUFFER_SIZE, file)) {
        lines[count].line_number = count + 1;  // Line number starts from 1
        count++;
    }
    fclose(file);
    return count;
}

// Function to search for a word in the lines
void search_lines(Line lines[], int total_lines, const char *search_term) {
    printf("Searching for: '%s'\n", search_term);
    int found = 0;
    for (int i = 0; i < total_lines; i++) {
        if (strstr(lines[i].text, search_term)) {
            printf("Found on line %d: %s", lines[i].line_number, lines[i].text);
            found = 1;
        }
    }
    if (!found) {
        printf("No occurrences found for '%s'.\n", search_term);
    }
}

// Function to display lines with amusing pagination
void display_lines(Line lines[], int total_lines) {
    int current_line = 0;
    while (current_line < total_lines) {
        printf("%s", lines[current_line].text);
        current_line++;
        if (current_line % 20 == 0) { // Pagination after every 20 lines
            printf("\n--- Press Enter to continue or type 'exit' to quit ---\n");
            char input[6];
            fgets(input, sizeof(input), stdin);
            if (strncmp(input, "exit", 4) == 0) {
                break;
            }
        }
    }
}

// Main function, orchestrating the flow
int main(int argc, char *argv[]) {
    // A wondrous investigation begins with command-line arguments
    if (argc < 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    Line lines[MAX_LINES];
    int total_lines = load_file(argv[1], lines, MAX_LINES);

    if (total_lines <= 0) {
        return 1; // Bail out if no lines to read
    }

    // A riddle arises: What would you like to do next?
    while (1) {
        printf("\nChoose an option:\n");
        printf("1. Read the ebook\n");
        printf("2. Search for a word\n");
        printf("3. Exit\n");
        printf("Enter your choice: ");

        int choice;
        scanf("%d", &choice);
        getchar(); // To consume the newline character

        switch (choice) {
            case 1:
                display_lines(lines, total_lines);
                break;
            case 2: {
                char search_term[BUFFER_SIZE];
                printf("Enter the word to search: ");
                fgets(search_term, sizeof(search_term), stdin);
                search_term[strcspn(search_term, "\n")] = 0; // Remove the trailing newline
                search_lines(lines, total_lines, search_term);
                break;
            }
            case 3:
                printf("Exiting the reader. Happy Reading!\n");
                return 0;
            default:
                printf("Invalid choice, please try again.\n");
                break;
        }
    }

    return 0; // Let the world know that we have finished our quest!
}