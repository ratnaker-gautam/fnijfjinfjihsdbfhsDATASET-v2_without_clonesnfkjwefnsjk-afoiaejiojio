//GPT-4o-mini DATASET v1.0 Category: Ebook reader ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINES 100
#define MAX_LINE_LENGTH 256

// Function to display the content of the book
void displayBook(FILE *file) {
    char line[MAX_LINE_LENGTH];
    int lineCount = 0;

    printf("\n--- Welcome to the eBook Reader! ---\n\n");

    while (fgets(line, sizeof(line), file) && lineCount < MAX_LINES) {
        printf("%s", line);
        lineCount++;
    }
}

// Function to show the menu options to the user
void showMenu() {
    printf("\n--- Menu Options ---\n");
    printf("1. Next Page\n");
    printf("2. Previous Page\n");
    printf("3. Exit\n");
    printf("-------------------\n");
    printf("Enter your choice: ");
}

// Function to read the book and allow navigation
void readBook(const char *filename) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        perror("Error opening file");
        return;
    }

    char line[MAX_LINE_LENGTH];
    int currentPage = 0;
    int totalPages = 0;

    // Count total lines in the book
    while (fgets(line, sizeof(line), file)) {
        totalPages++;
    }
    rewind(file);

    int linesPerPage = 5;  // Set how many lines per page
    totalPages = (totalPages + linesPerPage - 1) / linesPerPage;  // Calculate total pages

    // Main loop to navigate through the book
    int option;
    while (1) {
        displayBook(file);
        showMenu();
        scanf("%d", &option);

        switch (option) {
            case 1: // Next Page
                if (currentPage < totalPages - 1) {
                    currentPage++;
                    for (int i = 0; i < linesPerPage; i++) {
                        if (fgets(line, sizeof(line), file)) {
                            printf("%s", line);
                        }
                    }
                } else {
                    printf("You're already at the last page!\n");
                }
                break;
            case 2: // Previous Page
                if (currentPage > 0) {
                    currentPage--;
                    fseek(file, currentPage * linesPerPage * MAX_LINE_LENGTH, SEEK_SET);
                    for (int i = 0; i < linesPerPage; i++) {
                        if (fgets(line, sizeof(line), file)) {
                            printf("%s", line);
                        }
                    }
                } else {
                    printf("You're already at the first page!\n");
                }
                break;
            case 3: // Exit
                fclose(file);
                printf("Thank you for using the eBook Reader! Happy reading!\n");
                exit(0);
            default:
                printf("Invalid option. Please try again.\n");
        }
    }
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return EXIT_FAILURE;
    }

    readBook(argv[1]);
    return EXIT_SUCCESS;
}