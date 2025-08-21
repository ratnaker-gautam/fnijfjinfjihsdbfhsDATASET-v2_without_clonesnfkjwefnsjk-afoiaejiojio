//GPT-4o-mini DATASET v1.0 Category: Ebook reader ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 256
#define MAX_BUFFER_SIZE 1024

void displayBook(const char *filename);
void printMenu();
void clearBuffer();

int main() {
    char filename[100];
    
    printf("Welcome to the Simple Ebook Reader!\n");
    printf("Please enter the path of the text file you want to read: ");
    scanf("%99s", filename);

    displayBook(filename);
    
    return 0;
}

void displayBook(const char *filename) {
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        perror("Error opening file");
        exit(EXIT_FAILURE);
    }

    char line[MAX_LINE_LENGTH];
    int currentLine = 1;
    int totalLines = 0;

    // Calculate total lines
    while (fgets(line, sizeof(line), file)) {
        totalLines++;
    }
    rewind(file); // Go back to the start of the file

    printf("\nYou are reading: %s\n", filename);
    printf("Total lines in the book: %d\n", totalLines);
    
    while (1) {
        printf("\n--- Page %d ---\n", currentLine);
        
        int linesToRead = 0;
        // Read and display up to 10 lines
        while (linesToRead < 10 && fgets(line, sizeof(line), file)) {
            printf("%s", line);
            linesToRead++;
        }

        if (linesToRead == 0) {
            printf("End of the book reached.\n");
            break;
        }

        printMenu();
        
        char choice;
        clearBuffer();
        printf("Enter your choice: ");
        choice = getchar();
        
        if (choice == 'n' || choice == 'N') {
            currentLine += linesToRead;
        } else if (choice == 'p' || choice == 'P') {
            currentLine -= linesToRead * 2; // Go back two pages
            if (currentLine < 1) currentLine = 1;
            rewind(file); // Reset file pointer for re-reading
            for (int i = 0; i < currentLine - 1; ++i) {
                fgets(line, sizeof(line), file);
            }
        } else if (choice == 'q' || choice == 'Q') {
            printf("Exiting the reader. Goodbye!\n");
            break;
        } else {
            printf("Invalid choice. Please try again.\n");
        }
        
        // If we're at or past the end of the file, stop reading.
        if (currentLine > totalLines) {
            printf("You have reached the end of the book!\n");
            break;
        }
    }

    fclose(file);
}

void printMenu() {
    printf("\nMenu:\n");
    printf("n - Next page\n");
    printf("p - Previous page\n");
    printf("q - Quit the reader\n");
}

void clearBuffer() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF) {}
}