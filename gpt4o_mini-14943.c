//GPT-4o-mini DATASET v1.0 Category: Ebook reader ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_CHAPTERS 10
#define BUFFER_SIZE 1024

typedef struct {
    char title[100];
    char content[BUFFER_SIZE];
} Chapter;

void loadChapter(Chapter *chapter, const char *filename) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        perror("Could not open file");
        exit(EXIT_FAILURE);
    }
    
    // Read the chapter title
    fgets(chapter->title, sizeof(chapter->title), file);
    
    // Read the chapter content
    fread(chapter->content, sizeof(char), BUFFER_SIZE, file);
    fclose(file);
}

void displayChapter(Chapter *chapter) {
    printf("\n\n--- Begin Chapter: %s ---\n", chapter->title);
    printf("%s\n", chapter->content);
    
    // Here we introduce a bit of suspension
    printf("\n--- Press Enter to delve deeper into the void... ---\n");
    getchar();
}

void readerInterface(Chapter chapters[], int chapterCount) {
    printf("Welcome to the Mind-Bending Ebook Reader...\n");
    
    for (int i = 0; i < chapterCount; i++) {
        displayChapter(&chapters[i]);
        
        if (i < chapterCount - 1) {
            printf("As you turn the page, whispers echo through the air...\n");
            printf("Do you dare to continue? (y/n): ");
            char choice = getchar();
            getchar(); // Consume newline left by getchar
            if (choice != 'y') {
                printf("You chose to remain in the safety of ignorance...\n");
                break;
            }
        }
    }
    
    printf("You've reached the end... or have you?\n");
}

int main() {
    Chapter chapters[MAX_CHAPTERS];
    int chapterCount = 0;

    // Load chapters from files (you need to create these files)
    char *filenames[] = {
        "chapter1.txt",
        "chapter2.txt",
        "chapter3.txt"
        // Add more filenames as needed
    };

    chapterCount = sizeof(filenames) / sizeof(filenames[0]);
    
    for (int i = 0; i < chapterCount; i++) {
        loadChapter(&chapters[i], filenames[i]);
    }
    
    readerInterface(chapters, chapterCount);
    
    return 0;
}