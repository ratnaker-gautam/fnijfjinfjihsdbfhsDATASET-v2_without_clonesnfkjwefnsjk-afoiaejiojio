//GPT-4o-mini DATASET v1.0 Category: Ebook reader ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_TITLE_LENGTH 256
#define MAX_CONTENT_LENGTH 1024 * 10  // 10KB content limit
#define MAX_EBOOKS 100
#define BUFFER_SIZE 256

typedef struct {
    char title[MAX_TITLE_LENGTH];
    char content[MAX_CONTENT_LENGTH];
} Ebook;

void displayEbook(const Ebook *ebook) {
    printf("\nTitle: %s\n", ebook->title);
    printf("Content:\n%s\n", ebook->content);
}

int loadEbook(const char *filename, Ebook *ebook) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        printf("Could not open file %s for reading.\n", filename);
        return -1;
    }

    // Read the title
    if (fgets(ebook->title, MAX_TITLE_LENGTH, file) == NULL) {
        printf("Error reading title from file.\n");
        fclose(file);
        return -1;
    }
    ebook->title[strcspn(ebook->title, "\n")] = 0;  // Remove newline

    // Read the content
    if (fgets(ebook->content, MAX_CONTENT_LENGTH, file) == NULL) {
        printf("Error reading content from file.\n");
        fclose(file);
        return -1;
    }
    ebook->content[strcspn(ebook->content, "\n")] = 0;  // Remove the newline

    fclose(file);
    return 0;
}

void listEbooks(const Ebook ebooks[], int count) {
    printf("\nAvailable eBooks:\n");
    for (int i = 0; i < count; i++) {
        printf("%d. %s\n", i + 1, ebooks[i].title);
    }
}

void interactiveReader(Ebook *ebook) {
    char choice[BUFFER_SIZE];

    while (1) {
        printf("\nYou are reading '%s'.\n", ebook->title);
        printf("Options:\n");
        printf("1. Read Contents\n");
        printf("2. Next eBook\n");
        printf("3. Exit Reader\n");
        printf("Choose an option: ");

        fgets(choice, BUFFER_SIZE, stdin);
        switch (choice[0]) {
            case '1':
                displayEbook(ebook);
                break;
            case '2':
                printf("Next eBook (not implemented).\n");  // Placeholder for next eBook logic
                break;
            case '3':
                return;
            default:
                printf("Invalid choice! Please choose again.\n");
        }
    }
}

int main() {
    Ebook ebooks[MAX_EBOOKS];
    int ebookCount = 0;
    char filepath[BUFFER_SIZE];

    printf("Welcome to the C Ebook Reader!\n");

    // Load eBooks
    while (ebookCount < MAX_EBOOKS) {
        printf("Enter eBook file path (or 'exit' to stop): ");
        fgets(filepath, BUFFER_SIZE, stdin);
        filepath[strcspn(filepath, "\n")] = 0;  // Remove newline

        if (strcmp(filepath, "exit") == 0) {
            break;
        }

        if (loadEbook(filepath, &ebooks[ebookCount]) == 0) {
            ebookCount++;
        }
    }

    if (ebookCount == 0) {
        printf("No eBooks loaded. Exiting.\n");
        return 1;
    }

    listEbooks(ebooks, ebookCount);
    
    int currentEbookIndex = 0;
    while (1) {
        printf("Select an eBook to read (1-%d, or 0 to exit): ", ebookCount);
        fgets(filepath, BUFFER_SIZE, stdin);
        int index = atoi(filepath);

        if (index == 0) {
            printf("Exiting reader.\n");
            break;
        } else if (index < 1 || index > ebookCount) {
            printf("Invalid selection! Please try again.\n");
        } else {
            currentEbookIndex = index - 1;
            interactiveReader(&ebooks[currentEbookIndex]);
        }
    }

    return 0;
}