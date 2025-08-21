//GPT-4o-mini DATASET v1.0 Category: Ebook reader ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define PAGE_SIZE 512
#define MAX_BOOK_TITLE 100

void displayPage(const char *buffer, int page, int total_pages) {
    printf("\nPage %d of %d\n", page + 1, total_pages);
    for (int i = 0; i < PAGE_SIZE && buffer[i] != '\0'; i++) {
        putchar(buffer[i]);
        if (buffer[i] == '\n' && i < PAGE_SIZE - 1) {
            usleep(500000); // Pause for dramatic effect
        }
    }
}

void shockingTwist() {
    printf("\nSuddenly, the character you thought was the hero... was actually the villain! 😱\n");
    printf("You can't believe how twisted the plot has become! 🤯\n");
}

FILE* openBook(const char *filePath) {
    FILE *file = fopen(filePath, "r");
    if (!file) {
        perror("Error opening file");
        exit(EXIT_FAILURE);
    }
    return file;
}

void readBook(const char *filePath) {
    FILE *file = openBook(filePath);
    char buffer[PAGE_SIZE];
    char title[MAX_BOOK_TITLE];
    int total_pages = 0;

    // Calculate total lines for paging
    while (fgets(buffer, sizeof(buffer), file) != NULL) {
        total_pages++;
    }

    fseek(file, 0, SEEK_SET); // Reset file to the beginning

    int currentPage = 0;
    int command;

    while (1) {
        printf("\nPress 'n' for next page, 'p' for previous page, 'q' to quit: ");
        command = getchar();
        getchar(); // Consume the newline after input

        if (command == 'q') {
            printf("Exiting the reader. Have a great day!\n");
            break;
        } else if (command == 'n') {
            if (currentPage < total_pages) {
                fgets(buffer, sizeof(buffer), file);
                displayPage(buffer, currentPage, total_pages);
                currentPage++;

                // 50% chance to trigger a shocking twist
                if (rand() % 2 == 0 && currentPage == (total_pages / 2)) {
                    shockingTwist();
                }
            } else {
                printf("You are at the last page!\n");
            }
        } else if (command == 'p') {
            if (currentPage > 0) {
                fseek(file, (currentPage - 1) * PAGE_SIZE, SEEK_SET);
                fgets(buffer, sizeof(buffer), file);
                displayPage(buffer, --currentPage, total_pages);
            } else {
                printf("You are at the first page!\n");
            }
        } else {
            printf("Invalid command! Please try again.\n");
        }
    }

    fclose(file);
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        fprintf(stderr, "Usage: %s <ebook_file>\n", argv[0]);
        return EXIT_FAILURE;
    }

    srand(time(NULL)); // Seed for random twist
    printf("Welcome to the Ebook Reader!\n");
    readBook(argv[1]);
    
    return EXIT_SUCCESS;
}