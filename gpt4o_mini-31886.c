//GPT-4o-mini DATASET v1.0 Category: Ebook reader ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>

#define PAGE_SIZE 20

void displayPage(FILE *file, int page) {
    char buffer[256];
    int count = 0;
    
    // Calculate the beginning of the page to seek
    fseek(file, page * PAGE_SIZE * sizeof(buffer), SEEK_SET);
    
    printf("\n--- Page %d ---\n", page + 1);
    
    // Read and display lines for the current page
    while (fgets(buffer, sizeof(buffer), file) && count < PAGE_SIZE) {
        printf("%s", buffer);
        count++;
    }
    
    if (count == 0) {
        printf("End of book reached.\n");
    }
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
        return EXIT_FAILURE;
    }

    FILE *file = fopen(argv[1], "r");
    if (!file) {
        perror("Error opening file");
        return EXIT_FAILURE;
    }

    int page = 0;
    char command;
    
    do {
        displayPage(file, page);
        
        printf("\nNavigation: (n)ext page, (p)revious page, (q)uit: ");
        command = getchar();
        getchar(); // Consume newline

        switch (command) {
            case 'n':
                page++;
                break;
            
            case 'p':
                if (page > 0) {
                    page--;
                } else {
                    printf("You are already at the first page.\n");
                }
                break;
                
            case 'q':
                printf("Exiting the ebook reader.\n");
                break;

            default:
                printf("Invalid command. Please use 'n', 'p', or 'q'.\n");
        }

    } while (command != 'q');

    fclose(file);
    return EXIT_SUCCESS;
}