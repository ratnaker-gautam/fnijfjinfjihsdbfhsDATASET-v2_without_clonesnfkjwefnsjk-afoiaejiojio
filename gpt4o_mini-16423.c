//GPT-4o-mini DATASET v1.0 Category: Ebook reader ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define BUFFER_SIZE 1024

void display_menu() {
    printf("E-Book Reader Menu:\n");
    printf("1. Load a new book\n");
    printf("2. Quit\n");
    printf("Select an option: ");
}

void read_book(const char *filename) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        printf("Could not open file: %s\n", filename);
        return;
    }
    
    char buffer[BUFFER_SIZE];
    printf("\n--- Reading Book: %s ---\n", filename);
    
    while (fgets(buffer, sizeof(buffer), file)) {
        printf("%s", buffer);
    }
    
    fclose(file);
    printf("\n--- End of Book ---\n");
}

int main() {
    char choice;
    char filename[256];

    while (1) {
        display_menu();
        choice = getchar();
        getchar(); // Consume newline
        
        switch (choice) {
            case '1':
                printf("Enter the file name: ");
                fgets(filename, sizeof(filename), stdin);
                // Remove newline character from filename
                filename[strcspn(filename, "\n")] = 0;
                read_book(filename);
                break;
            case '2':
                printf("Exiting E-Book Reader. Goodbye!\n");
                exit(0);
            default:
                printf("Invalid option. Please try again.\n");
        }
    }
    
    return 0;
}