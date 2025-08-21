//GPT-4o-mini DATASET v1.0 Category: Ebook reader ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 256
#define PAGE_SIZE 20

void read_file(const char* filename);
void display_page(FILE* file, int* page_number);
void clear_screen();

int main(int argc, char* argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <ebook_file.txt>\n", argv[0]);
        return EXIT_FAILURE;
    }

    const char* filename = argv[1];
    read_file(filename);

    return EXIT_SUCCESS;
}

void read_file(const char* filename) {
    FILE* file = fopen(filename, "r");
    if (!file) {
        fprintf(stderr, "Could not open file %s\n", filename);
        return;
    }

    int page_number = 0;
    char command[10];

    do {
        clear_screen();
        display_page(file, &page_number);

        printf("\nPress 'n' for next page, 'q' to quit: ");
        fgets(command, sizeof(command), stdin);

        if (command[0] == 'n') {
            page_number++;
        }

    } while (command[0] != 'q' && command[0] != 'Q');

    fclose(file);
    printf("Thank you for reading! Have a great day!\n");
}

void display_page(FILE* file, int* page_number) {
    char line[MAX_LINE_LENGTH];
    int lines_read = 0;

    // Move to the selected page
    fseek(file, (*page_number) * PAGE_SIZE * MAX_LINE_LENGTH, SEEK_SET);

    printf("Page %d:\n", *page_number + 1);
    while (lines_read < PAGE_SIZE && fgets(line, sizeof(line), file) != NULL) {
        printf("%s", line);
        lines_read++;
    }

    if (lines_read < PAGE_SIZE) {
        printf("\n*** End of File Reached ***\n");
    }
}

void clear_screen() {
    printf("\033[H\033[J"); // ANSI escape code to clear the screen
}