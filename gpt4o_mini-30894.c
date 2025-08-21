//GPT-4o-mini DATASET v1.0 Category: Ebook reader ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 256
#define PAGE_SIZE 5

void display_help() {
    printf("Ebook Reader - Mathematical Edition\n");
    printf("Commands:\n");
    printf("n : Next page\n");
    printf("p : Previous page\n");
    printf("s : Search for a term\n");
    printf("q : Quit the program\n");
    printf("h : Help\n");
}

void load_file(const char *filename, char lines[][MAX_LINE_LENGTH], int *line_count) {
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        perror("Error opening file");
        exit(EXIT_FAILURE);
    }

    *line_count = 0;
    while (fgets(lines[*line_count], MAX_LINE_LENGTH, file) != NULL) {
        (*line_count)++;
    }
    fclose(file);
}

void display_page(char lines[][MAX_LINE_LENGTH], int line_count, int page_number) {
    int start_line = page_number * PAGE_SIZE;
    if (start_line >= line_count) {
        printf("End of document reached. Going to last page.\n");
        start_line = line_count - (line_count % PAGE_SIZE);
    }
    
    for (int i = start_line; i < start_line + PAGE_SIZE && i < line_count; i++) {
        printf("%s", lines[i]);
    }
}

void search_in_file(char lines[][MAX_LINE_LENGTH], int line_count, const char *term) {
    printf("Searching for '%s'...\n", term);
    int found = 0;
    for (int i = 0; i < line_count; i++) {
        if (strstr(lines[i], term) != NULL) {
            printf("Found on line %d: %s", i + 1, lines[i]);
            found = 1;
        }
    }
    if (!found) {
        printf("No occurrences of '%s' found.\n", term);
    }
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return EXIT_FAILURE;
    }

    char lines[1000][MAX_LINE_LENGTH]; // Storage for lines in the Ebook
    int line_count = 0;
    load_file(argv[1], lines, &line_count);

    display_help();

    int current_page = 0;
    char command;
    
    while (1) {
        display_page(lines, line_count, current_page);
        printf("\nEnter command: ");
        command = getchar();
        while (getchar() != '\n'); // Clear input buffer

        if (command == 'n') {
            current_page++;
        } else if (command == 'p') {
            if (current_page > 0) {
                current_page--;
            } else {
                printf("You are already on the first page.\n");
            }
        } else if (command == 's') {
            char search_term[MAX_LINE_LENGTH];
            printf("Enter search term: ");
            fgets(search_term, MAX_LINE_LENGTH, stdin);
            search_term[strcspn(search_term, "\n")] = 0; // Remove newline character
            search_in_file(lines, line_count, search_term);
        } else if (command == 'q') {
            printf("Exiting the Ebook Reader. Goodbye!\n");
            break;
        } else if (command == 'h') {
            display_help();
        } else {
            printf("Invalid command. Type 'h' for help.\n");
        }
    }

    return EXIT_SUCCESS;
}