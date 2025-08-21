//GPT-4o-mini DATASET v1.0 Category: Ebook reader ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <string.h>
#include <unistd.h>

#define MAX_EBOOKS 5
#define MAX_PAGES 50
#define PAGE_SIZE 256

typedef struct {
    char title[50];
    char pages[MAX_PAGES][PAGE_SIZE];
    int totalPages;
} Ebook;

typedef struct {
    Ebook *ebook;
    int currentPage;
    pthread_mutex_t *lock;
} Reader;

Ebook ebooks[MAX_EBOOKS];
int totalEbooks = 0;

void loadEbook(const char *title, const char *content) {
    if (totalEbooks >= MAX_EBOOKS) {
        printf("Maximum ebook limit reached!\n");
        return;
    }
    
    strcpy(ebooks[totalEbooks].title, title);
    char *line = strtok(content, "\n");
    int pageIndex = 0;
    
    while (line != NULL && pageIndex < MAX_PAGES) {
        strcpy(ebooks[totalEbooks].pages[pageIndex], line);
        line = strtok(NULL, "\n");
        pageIndex++;
    }
    
    ebooks[totalEbooks].totalPages = pageIndex;
    totalEbooks++;
}

void *readEbook(void *arg) {
    Reader *reader = (Reader *)arg;
    Ebook *ebook = reader->ebook;
    int currentPage = reader->currentPage;

    pthread_mutex_lock(reader->lock);
    while (currentPage < ebook->totalPages) {
        printf("Reading %s - Page %d: %s\n", ebook->title, currentPage + 1, ebook->pages[currentPage]);
        currentPage++;
        sleep(1); // Simulate reading time
    }
    pthread_mutex_unlock(reader->lock);
    return NULL;
}

void bookmarkPage(int pageNumber, int *bookmarks, int *bookmarkCount) {
    if (*bookmarkCount < MAX_PAGES && pageNumber >= 0 && pageNumber < MAX_PAGES) {
        bookmarks[(*bookmarkCount)++] = pageNumber;
        printf("Bookmarked page %d.\n", pageNumber + 1);
    } else {
        printf("Failed to bookmark page %d.\n", pageNumber + 1);
    }
}

void loadEbooks() {
    const char *content1 = "This is the first page of the first ebook.\nThis is the second page of the first ebook.\nAnd here is the third.";
    loadEbook("Ebook One", content1);
    
    const char *content2 = "Welcome to the second ebook!\nPage two is interesting.\nPage three is even better!";
    loadEbook("Ebook Two", content2);
}

int main() {
    loadEbooks();

    for (int i = 0; i < totalEbooks; i++) {
        printf("Loaded: %s with %d pages.\n", ebooks[i].title, ebooks[i].totalPages);
    }

    pthread_mutex_t lock;
    pthread_mutex_init(&lock, NULL);
    Reader readers[MAX_EBOOKS];
    pthread_t threads[MAX_EBOOKS];
    int bookmarks[MAX_PAGES] = {0};
    int bookmarkCount = 0;

    for (int i = 0; i < totalEbooks; i++) {
        readers[i].ebook = &ebooks[i];
        readers[i].currentPage = 0;
        readers[i].lock = &lock;

        pthread_create(&threads[i], NULL, readEbook, &readers[i]);
    }

    // Simulate adding bookmarks
    sleep(2);
    bookmarkPage(1, bookmarks, &bookmarkCount); // Bookmark page 2 of the first ebook
    bookmarkPage(0, bookmarks, &bookmarkCount); // Bookmark page 1 of the second ebook

    for (int i = 0; i < totalEbooks; i++) {
        pthread_join(threads[i], NULL);
    }

    pthread_mutex_destroy(&lock);

    printf("All ebooks have been read.\n");
    printf("You have bookmarked %d pages.\n", bookmarkCount);
    
    return 0;
}