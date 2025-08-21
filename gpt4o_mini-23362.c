//GPT-4o-mini DATASET v1.0 Category: Ebook reader ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_CHAPTERS 100
#define MAX_TITLE_LEN 100
#define MAX_CONTENT_LEN 4096

typedef struct {
    char title[MAX_TITLE_LEN];
    char content[MAX_CONTENT_LEN];
} Chapter;

typedef struct {
    char bookTitle[MAX_TITLE_LEN];
    Chapter chapters[MAX_CHAPTERS];
    int chapterCount;
} Ebook;

void initEbook(Ebook *ebook, const char *title) {
    strncpy(ebook->bookTitle, title, MAX_TITLE_LEN);
    ebook->chapterCount = 0;
}

void addChapter(Ebook *ebook, const char *title, const char *content) {
    if (ebook->chapterCount >= MAX_CHAPTERS) {
        printf("Maximum chapter limit reached.\n");
        return;
    }
    
    Chapter *newChapter = &ebook->chapters[ebook->chapterCount++];
    strncpy(newChapter->title, title, MAX_TITLE_LEN);
    strncpy(newChapter->content, content, MAX_CONTENT_LEN);
}

void displayEbook(Ebook *ebook) {
    printf("Ebook Title: %s\n", ebook->bookTitle);
    for (int i = 0; i < ebook->chapterCount; i++) {
        printf("Chapter %d: %s\n", i + 1, ebook->chapters[i].title);
    }
}

void readChapter(Ebook *ebook, int chapterIndex) {
    if (chapterIndex < 0 || chapterIndex >= ebook->chapterCount) {
        printf("Invalid chapter number.\n");
        return;
    }
    
    Chapter *chapter = &ebook->chapters[chapterIndex];
    printf("\n--- %s ---\n", chapter->title);
    printf("%s\n", chapter->content);
}

void searchEbook(Ebook *ebook, const char *keyword) {
    printf("Searching for '%s' in %s...\n", keyword, ebook->bookTitle);
    for (int i = 0; i < ebook->chapterCount; i++) {
        if (strstr(ebook->chapters[i].content, keyword) != NULL) {
            printf("Keyword found in Chapter %d: %s\n", i + 1, ebook->chapters[i].title);
        }
    }
}

int main() {
    Ebook myEbook;
    initEbook(&myEbook, "Adventures in C Programming");

    addChapter(&myEbook, "Chapter 1: Introduction", "This chapter introduces the basics of C programming.");
    addChapter(&myEbook, "Chapter 2: Variables and Data Types", "In this chapter, we cover variables and data types.");
    addChapter(&myEbook, "Chapter 3: Control Structures", "Learn about control structures in C programming.");

    displayEbook(&myEbook);

    int chapterToRead;
    printf("Enter the chapter number to read: ");
    scanf("%d", &chapterToRead);
    readChapter(&myEbook, chapterToRead - 1);

    char keyword[MAX_TITLE_LEN];
    printf("Enter a keyword to search for: ");
    scanf("%s", keyword);
    searchEbook(&myEbook, keyword);

    return 0;
}