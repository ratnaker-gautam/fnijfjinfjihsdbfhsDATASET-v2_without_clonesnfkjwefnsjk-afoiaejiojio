//GPT-4o-mini DATASET v1.0 Category: Browser Plugin ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_URL_LENGTH 256
#define MAX_TITLE_LENGTH 256
#define MAX_HISTORY 10

typedef struct Page {
    char url[MAX_URL_LENGTH];
    char title[MAX_TITLE_LENGTH];
} Page;

typedef struct History {
    Page pages[MAX_HISTORY];
    int count;
} History;

void initializeHistory(History *history) {
    history->count = 0;
}

void addPageToHistory(History *history, const char *url, const char *title) {
    if (history->count < MAX_HISTORY) {
        strcpy(history->pages[history->count].url, url);
        strcpy(history->pages[history->count].title, title);
        history->count++;
    } else {
        // Remove the oldest page and shift the rest
        for (int i = 1; i < MAX_HISTORY; i++) {
            history->pages[i - 1] = history->pages[i];
        }
        strcpy(history->pages[MAX_HISTORY - 1].url, url);
        strcpy(history->pages[MAX_HISTORY - 1].title, title);
    }
}

void displayHistory(const History *history) {
    printf("Historical Chronicles of Our Favor'd Browsing:\n");
    for (int i = 0; i < history->count; i++) {
        printf("%d. %s - %s\n", i + 1, history->pages[i].title, history->pages[i].url);
    }
}

void fetchPage(const char *url, char *title) {
    // This function simulates fetching a page and titles are set arbitrarily for demonstration
    if (strstr(url, "castle") != NULL) {
        strcpy(title, "The Grand Castle of Shadows");
    } else if (strstr(url, "knight") != NULL) {
        strcpy(title, "Valiant Knights of the Realm");
    } else {
        strcpy(title, "Unknown Lands");
    }
}

void browse(const char *url, History *history) {
    char title[MAX_TITLE_LENGTH];
    fetchPage(url, title);
    printf("You have traversed to: %s\n", title);
    addPageToHistory(history, url, title);
}

int main() {
    History history;
    initializeHistory(&history);

    char command[MAX_URL_LENGTH];
    
    printf("Hark! Enter the URLs of kingdoms thou wish to explore ('stop' to cease traveling):\n");

    while (1) {
        printf("Enter a URL: ");
        fgets(command, MAX_URL_LENGTH, stdin);
        command[strcspn(command, "\n")] = 0;  // Remove newline

        if (strcmp(command, "stop") == 0) {
            break;
        }

        browse(command, &history);
        displayHistory(&history);
    }

    printf("Thou hast ceased thy travels!\n");
    return 0;
}