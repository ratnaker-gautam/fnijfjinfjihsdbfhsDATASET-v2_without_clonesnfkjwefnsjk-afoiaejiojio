//GPT-4o-mini DATASET v1.0 Category: Ebook reader ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 256
#define PAGE_LINES 20

void display_page(FILE *file, int start_line) {
    char line[MAX_LINE_LENGTH];
    int current_line = 0;

    fseek(file, 0, SEEK_SET); // reset to the beginning of the file

    while (current_line < start_line && fgets(line, sizeof(line), file)) {
        current_line++;
    }

    printf("\n--- Page %d ---\n", (start_line / PAGE_LINES) + 1);
    
    for (int i = 0; i < PAGE_LINES; i++) {
        if (fgets(line, sizeof(line), file) != NULL) {
            printf("%s", line);
        } else {
            break; // Reached end of file
        }
    }
    
    printf("-----------------\n");
}

void read_ebook(const char *filename) {
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        perror("Could not open file");
        return;
    }

    int total_lines = 0;
    char buffer[MAX_LINE_LENGTH];
    
    // Count total lines
    while (fgets(buffer, sizeof(buffer), file) != NULL) {
        total_lines++;
    }

    int start_line = 0;
    char command;

    do {
        display_page(file, start_line);

        if (start_line < total_lines - PAGE_LINES) {
            printf("Press 'n' for next page, 'p' for previous page, or 'q' to quit: ");
            scanf(" %c", &command);

            if (command == 'n') {
                start_line += PAGE_LINES;
            } else if (command == 'p') {
                start_line = (start_line - PAGE_LINES < 0) ? 0 : start_line - PAGE_LINES;
            }
        } else {
            printf("You are at the last page. Press 'p' for previous page or 'q' to quit: ");
            scanf(" %c", &command);
            if (command == 'p') {
                start_line = (start_line - PAGE_LINES < 0) ? 0 : start_line - PAGE_LINES;
            }
        }

    } while (command != 'q');

    fclose(file);
    printf("Exiting the ebook reader...\n");
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <ebook_filename>\n", argv[0]);
        return 1;
    }

    read_ebook(argv[1]);
    return 0;
}