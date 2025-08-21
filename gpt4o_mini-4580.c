//GPT-4o-mini DATASET v1.0 Category: Ebook reader ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_CHAPTERS 50
#define MAX_TITLE_LENGTH 100
#define MAX_CONTENT_LENGTH 1000

typedef struct {
    char title[MAX_TITLE_LENGTH];
    char content[MAX_CONTENT_LENGTH];
} Chapter;

typedef struct {
    char title[MAX_TITLE_LENGTH];
    Chapter chapters[MAX_CHAPTERS];
    int chapter_count;
} Ebook;

void load_ebook(Ebook *ebook, const char *filename) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        perror("Failed to open the ebook file");
        exit(EXIT_FAILURE);
    }

    fscanf(file, "Ebook: %[^\n]\n", ebook->title);
    ebook->chapter_count = 0;

    while (fgets(ebook->chapters[ebook->chapter_count].title, sizeof(ebook->chapters[0].title), file) != NULL) {
        if (strcmp(ebook->chapters[ebook->chapter_count].title, "\n") == 0) {
            break; // End of chapters
        }
        fgets(ebook->chapters[ebook->chapter_count].content, sizeof(ebook->chapters[0].content), file);
        ebook->chapter_count++;
    }

    fclose(file);
}

void display_chapter(Chapter *chapter) {
    printf("\nChapter: %s", chapter->title);
    printf("%s", chapter->content);
}

void display_menu(Ebook *ebook) {
    printf("\nEbook: %s\n", ebook->title);
    printf("Chapters:\n");
    for (int i = 0; i < ebook->chapter_count; i++) {
        printf("%d. %s", i + 1, ebook->chapters[i].title);
    }
    printf("%d. Exit\n", ebook->chapter_count + 1);
}

int main() {
    Ebook myEbook;
    load_ebook(&myEbook, "my_ebook.txt");

    int choice;

    do {
        display_menu(&myEbook);
        printf("Select a chapter to read (1-%d): ", myEbook.chapter_count + 1);
        scanf("%d", &choice);

        if (choice >= 1 && choice <= myEbook.chapter_count) {
            display_chapter(&myEbook.chapters[choice - 1]);
            printf("Press Enter to continue...");
            getchar(); // Consume newline
            getchar(); // Wait for Enter
        } else if (choice == myEbook.chapter_count + 1) {
            printf("Exiting the ebook reader. Goodbye!\n");
        } else {
            printf("Invalid choice! Please select a valid chapter.\n");
        }
    } while (choice != myEbook.chapter_count + 1);

    return 0;
}