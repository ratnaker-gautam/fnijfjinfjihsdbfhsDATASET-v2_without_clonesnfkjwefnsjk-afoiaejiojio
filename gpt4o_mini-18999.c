//GPT-4o-mini DATASET v1.0 Category: Ebook reader ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_EBOOKS 100
#define MAX_TITLE_LENGTH 100
#define PAGE_SIZE 20

typedef struct {
    char title[MAX_TITLE_LENGTH];
    char filename[MAX_TITLE_LENGTH];
} EBook;

EBook ebooks[MAX_EBOOKS];
int ebook_count = 0;

void add_ebook(const char *title, const char *filename) {
    if (ebook_count < MAX_EBOOKS) {
        strncpy(ebooks[ebook_count].title, title, MAX_TITLE_LENGTH);
        strncpy(ebooks[ebook_count].filename, filename, MAX_TITLE_LENGTH);
        ebook_count++;
    }
}

void load_ebooks() {
    add_ebook("Ebook 1", "ebook1.txt");
    add_ebook("Ebook 2", "ebook2.txt");
    add_ebook("C Programming Language", "c_programming.txt");
    add_ebook("Algorithms Unlocked", "algorithms_unlocked.txt");
}

void display_ebooks() {
    printf("Available Ebooks:\n");
    for (int i = 0; i < ebook_count; i++) {
        printf("%d: %s\n", i + 1, ebooks[i].title);
    }
}

void read_ebook(const char *filename) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        printf("Error opening file: %s\n", filename);
        return;
    }

    char line[256];
    int line_count = 0;

    while (fgets(line, sizeof(line), file)) {
        printf("%s", line);
        line_count++;

        if (line_count % PAGE_SIZE == 0) {
            printf("Press Enter to continue...");
            getchar();
        }
    }

    fclose(file);
}

int main() {
    load_ebooks();
    int choice;

    while (1) {
        display_ebooks();
        printf("Select an ebook to read (1-%d) or 0 to exit: ", ebook_count);
        scanf("%d", &choice);
        getchar();  // Consume leftover newline

        if (choice == 0) {
            break;
        } else if (choice < 1 || choice > ebook_count) {
            printf("Invalid choice. Please try again.\n");
        } else {
            read_ebook(ebooks[choice - 1].filename);
        }
    }

    printf("Thank you for using the ebook reader!\n");
    return 0;
}