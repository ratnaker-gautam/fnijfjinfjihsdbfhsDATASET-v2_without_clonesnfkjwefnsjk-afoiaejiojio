//GPT-4o-mini DATASET v1.0 Category: Ebook reader ; Style: portable
#include <stdio.h>
#include <stdlib.h>

#define PAGE_SIZE 20
#define MAX_FILENAME_LENGTH 100

void clearScreen() {
    printf("\033[H\033[J"); // ANSI escape code to clear the screen
}

void displayPage(FILE *file, int pageNum) {
    char line[256];
    int lineCount = 0;
    int startLine = pageNum * PAGE_SIZE;

    // Move the file pointer to the starting line for the requested page number
    fseek(file, 0, SEEK_SET);
    while (lineCount < startLine && fgets(line, sizeof(line), file)) {
        lineCount++;
    }

    // Read and display the lines for one page
    while (lineCount < startLine + PAGE_SIZE && fgets(line, sizeof(line), file)) {
        printf("%s", line);
        lineCount++;
    }
}

void viewEbook(const char *filename) {
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        printf("Error opening file: %s\n", filename);
        return;
    }

    int pageNum = 0;
    char command;

    do {
        clearScreen();
        printf("=== E-Book Reader ===\n");
        printf("File: %s\n", filename);
        printf("Page: %d\n", pageNum + 1);
        printf("=====================\n");
        displayPage(file, pageNum);
        printf("\nCommand: (n) Next, (p) Previous, (q) Quit\n");

        command = getchar();
        getchar(); // To consume newline after entering command

        if (command == 'n') {
            pageNum++;
        } else if (command == 'p' && pageNum > 0) {
            pageNum--;
        }

    } while (command != 'q');

    fclose(file);
}

int main() {
    char filename[MAX_FILENAME_LENGTH];

    printf("Welcome to the E-Book Reader!\n");
    printf("Please enter the filename to read: ");
    fgets(filename, sizeof(filename), stdin);
    filename[strcspn(filename, "\n")] = 0; // Remove newline character

    viewEbook(filename);

    return 0;
}