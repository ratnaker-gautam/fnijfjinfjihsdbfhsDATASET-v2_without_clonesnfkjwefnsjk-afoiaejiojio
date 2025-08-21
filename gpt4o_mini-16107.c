//GPT-4o-mini DATASET v1.0 Category: Browser Plugin ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <pthread.h>
#include <stdbool.h>

#define MAX_URL_LENGTH 2048
#define MAX_HISTORY 100
#define PLUGIN_NAME "SimpleURLHistoryPlugin"

typedef struct {
    char urls[MAX_HISTORY][MAX_URL_LENGTH];
    int count;
    pthread_mutex_t lock;
} URLHistory;

URLHistory history;

void initHistory() {
    history.count = 0;
    pthread_mutex_init(&history.lock, NULL);
}

void addURL(const char *url) {
    pthread_mutex_lock(&history.lock);
    if (history.count < MAX_HISTORY) {
        strncpy(history.urls[history.count], url, MAX_URL_LENGTH - 1);
        history.urls[history.count][MAX_URL_LENGTH - 1] = '\0';
        history.count++;
    } else {
        // If history is full, remove the oldest entry
        for (int i = 1; i < MAX_HISTORY; i++) {
            strncpy(history.urls[i - 1], history.urls[i], MAX_URL_LENGTH);
        }
        strncpy(history.urls[MAX_HISTORY - 1], url, MAX_URL_LENGTH - 1);
        history.urls[MAX_HISTORY - 1][MAX_URL_LENGTH - 1] = '\0';
    }
    pthread_mutex_unlock(&history.lock);
}

void printHistory() {
    pthread_mutex_lock(&history.lock);
    printf("URL History:\n");
    for (int i = 0; i < history.count; i++) {
        printf("%d: %s\n", i + 1, history.urls[i]);
    }
    pthread_mutex_unlock(&history.lock);
}

bool isValidURL(const char *url) {
    // A rudimentary URL validation
    if (strstr(url, "http://") || strstr(url, "https://")) {
        return true;
    }
    return false;
}

void* browserEventHandler(void *arg) {
    char url[MAX_URL_LENGTH];
    while (true) {
        printf("Enter a URL (or type 'exit' to quit): ");
        fgets(url, sizeof(url), stdin);
        url[strcspn(url, "\n")] = '\0'; // Remove trailing newline
        
        if (strcmp(url, "exit") == 0) {
            break;
        }

        if (isValidURL(url)) {
            addURL(url);
            printf("Added URL: %s\n", url);
        } else {
            printf("Invalid URL format. Please enter a valid URL.\n");
        }

        printHistory();
    }
    return NULL;
}

int main() {
    printf("Starting %s...\n", PLUGIN_NAME);
    initHistory();

    pthread_t eventThread;
    if (pthread_create(&eventThread, NULL, browserEventHandler, NULL) != 0) {
        perror("Failed to create thread");
        exit(EXIT_FAILURE);
    }

    // Wait for the thread to finish
    pthread_join(eventThread, NULL);
    
    // Cleanup resources
    pthread_mutex_destroy(&history.lock);
    printf("Exiting %s. Goodbye!\n", PLUGIN_NAME);
    return 0;
}