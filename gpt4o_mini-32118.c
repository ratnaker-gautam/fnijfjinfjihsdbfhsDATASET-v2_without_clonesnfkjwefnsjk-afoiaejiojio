//GPT-4o-mini DATASET v1.0 Category: Ebook reader ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define PAGE_SIZE 20
#define MAX_TITLE_LENGTH 100

void displayPage(const char *content, int startLine, int endLine) {
    printf("\n");
    for (int i = startLine; i < endLine && content[i] != '\0'; i++) {
        putchar(content[i]);
    }
    printf("\n");
    printf("\nPress Enter to continue, or type 'exit' to close the reader...\n");
}

void readBook(const char *filename) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        printf("Could not open file: %s\n", filename);
        return;
    }

    // Read the entire book content into memory
    char *content = malloc(1000000); // Allocate 1 MB for the contents
    if (!content) {
        printf("Memory allocation failed!\n");
        fclose(file);
        return;
    }

    size_t bytesRead = fread(content, 1, 999999, file);
    content[bytesRead] = '\0'; // Null terminate the string
    fclose(file);

    int totalLines = 0;
    for (int i = 0; content[i] != '\0'; i++) {
        if (content[i] == '\n') {
            totalLines++;
        }
    }

    int currentPage = 0;
    char input[10];

    while (currentPage * PAGE_SIZE < totalLines) {
        int startLine = currentPage * PAGE_SIZE;
        int endLine = startLine + PAGE_SIZE;

        // Display the current page
        int lineCounter = 0;
        for (int i = 0; i < bytesRead; i++) {
            if (content[i] == '\n') {
                lineCounter++;
            }
            if (lineCounter >= startLine && lineCounter < endLine) {
                putchar(content[i]);
            }
            if (lineCounter >= endLine) {
                break;
            }
        }

        printf("\nPage %d of %d\n", currentPage + 1, (totalLines + PAGE_SIZE - 1) / PAGE_SIZE);
        
        // Wait for user input
        printf("\nType 'next' for the next page or 'exit' to quit: ");
        fgets(input, sizeof(input), stdin);
        input[strcspn(input, "\n")] = 0; // Remove newline character

        if (strcmp(input, "next") == 0) {
            currentPage++;
        } else if (strcmp(input, "exit") == 0) {
            break;
        } else {
            printf("Invalid option! Please type 'next' or 'exit'.\n");
        }
    }

    free(content);
}

int main() {
    printf("Welcome to the Peaceful Ebook Reader!\n");
    printf("Please enter the name of the book file (e.g., book.txt): ");

    char filename[MAX_TITLE_LENGTH];
    fgets(filename, sizeof(filename), stdin);
    filename[strcspn(filename, "\n")] = 0; // Remove newline character

    readBook(filename);
    printf("Thank you for using the Peaceful Ebook Reader. Happy reading!\n");
    
    return 0;
}