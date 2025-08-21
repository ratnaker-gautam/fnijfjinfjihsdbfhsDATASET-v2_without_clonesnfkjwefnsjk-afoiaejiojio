//GPT-4o-mini DATASET v1.0 Category: Ebook reader ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>

#define PAGE_SIZE 50 // Number of lines to display per page

void displayPage(FILE *file, int pageNum) {
    char buffer[256];
    int startLine = pageNum * PAGE_SIZE;
    int i;

    // Move to the start line of the page
    fseek(file, 0, SEEK_SET);
    for (i = 0; i < startLine && !feof(file); i++) {
        fgets(buffer, sizeof(buffer), file);
    }

    printf("\n--- Page %d ---\n\n", pageNum + 1);
    for (i = 0; i < PAGE_SIZE && !feof(file); i++) {
        if (fgets(buffer, sizeof(buffer), file) != NULL) {
            printf("%s", buffer);
        }
    }
    printf("\n--- End of Page %d ---\n", pageNum + 1);
}

int countLinesInFile(FILE *file) {
    int lines = 0;
    char buffer[256];

    // Count lines in the file
    fseek(file, 0, SEEK_SET);
    while (fgets(buffer, sizeof(buffer), file) != NULL) {
        lines++;
    }
    return lines;
}

void readEbook(const char *filename) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        printf("Error opening file: %s\n", filename);
        return;
    }

    int totalLines = countLinesInFile(file);
    int totalPages = (totalLines + PAGE_SIZE - 1) / PAGE_SIZE; // Calculate total pages
    int currentPage = 0;
    char command;

    while (1) {
        displayPage(file, currentPage);
        
        if (currentPage < totalPages - 1) {
            printf("N: Next Page | P: Previous Page | Q: Quit\n");
            printf("Enter command: ");
            command = getchar();
            getchar(); // Consume the newline character

            if (command == 'N' || command == 'n') {
                currentPage++;
            } else if (command == 'P' || command == 'p') {
                if (currentPage > 0) {
                    currentPage--;
                }
            } else if (command == 'Q' || command == 'q') {
                printf("Exiting the ebook reader.\n");
                break;
            }
        } else if (currentPage == totalPages - 1) {
            printf("N: Next Page (End) | P: Previous Page | Q: Quit\n");
            printf("Enter command: ");
            command = getchar();
            getchar(); // Consume the newline character

            if (command == 'P' || command == 'p') {
                if (currentPage > 0) {
                    currentPage--;
                }
            } else if (command == 'Q' || command == 'q') {
                printf("Exiting the ebook reader.\n");
                break;
            }
        } else {
            printf("You are already on the first page.\n");
        }
    }

    fclose(file);
}

int main() {
    char filename[100];

    printf("Welcome to the C Ebook Reader!\n");
    printf("Please enter the filename of the ebook (e.g., ebook.txt): ");
    fgets(filename, sizeof(filename), stdin);
    
    // Remove newline character at the end
    size_t len = strlen(filename);
    if (len > 0 && filename[len - 1] == '\n') {
        filename[len - 1] = '\0';
    }

    readEbook(filename);

    return 0;
}