//GPT-4o-mini DATASET v1.0 Category: Ebook reader ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_EBOOKS 10
#define MAX_TITLE_LENGTH 100
#define MAX_CONTENT_LENGTH 1000

typedef struct {
    char title[MAX_TITLE_LENGTH];
    char content[MAX_CONTENT_LENGTH];
    int totalPages;
    int pagesRead;
    time_t startTime;
    time_t endTime;
} Ebook;

void loadEbook(Ebook *ebook, const char *title, const char *content) {
    strncpy(ebook->title, title, MAX_TITLE_LENGTH);
    strncpy(ebook->content, content, MAX_CONTENT_LENGTH);
    ebook->totalPages = (int)(strlen(content) / 100) + 1; // Assume 100 characters per page
    ebook->pagesRead = 0;
    ebook->startTime = 0;
    ebook->endTime = 0;
}

void startReading(Ebook *ebook) {
    ebook->startTime = time(NULL);
    printf("Started reading '%s'\n", ebook->title);
}

void readPages(Ebook *ebook, int pages) {
    if (ebook->pagesRead + pages > ebook->totalPages) {
        pages = ebook->totalPages - ebook->pagesRead; // Only read the remaining pages
    }

    if (pages > 0) {
        ebook->pagesRead += pages;
        printf("Read %d pages of '%s'. Total pages read: %d/%d\n",
               pages, ebook->title, ebook->pagesRead, ebook->totalPages);
    } else {
        printf("No pages left to read in '%s'\n", ebook->title);
    }
}

void stopReading(Ebook *ebook) {
    ebook->endTime = time(NULL);
    double timeSpent = difftime(ebook->endTime, ebook->startTime);
    double averageSpeed = (double)ebook->pagesRead / (timeSpent / 3600.0); // pages per hour

    printf("Stopped reading '%s'.\n", ebook->title);
    printf("Total time spent: %.2f hours\n", timeSpent / 3600.0);
    printf("Average reading speed: %.2f pages per hour\n", averageSpeed);
}

void displayStatistics(Ebook ebooks[], int ebookCount) {
    printf("\nReading Statistics:\n");
    for (int i = 0; i < ebookCount; i++) {
        printf("Ebook: %s\n", ebooks[i].title);
        printf("Total Pages: %d, Pages Read: %d\n", ebooks[i].totalPages, ebooks[i].pagesRead);
        if (ebooks[i].pagesRead > 0) {
            double timeSpent = difftime(ebooks[i].endTime, ebooks[i].startTime);
            double averageSpeed = (double)ebooks[i].pagesRead / (timeSpent / 3600.0);
            printf("Time spent: %.2f hours, Average speed: %.2f pages/hour\n",
                   timeSpent / 3600.0, averageSpeed);
        }
        printf("---------------\n");
    }
}

int main() {
    Ebook ebooks[MAX_EBOOKS];
    int eBookCount = 0;

    loadEbook(&ebooks[eBookCount++], "The Great Gatsby", "In my younger and more vulnerable years my father gave me some advice that I’ve been turning over in my mind ever since.");
    loadEbook(&ebooks[eBookCount++], "1984", "It was a bright cold day in April, and the clocks were striking thirteen.");
    
    for (int i = 0; i < eBookCount; i++) {
        startReading(&ebooks[i]);
        readPages(&ebooks[i], 3); // read 3 pages
        stopReading(&ebooks[i]);
    }

    displayStatistics(ebooks, eBookCount);
    return 0;
}