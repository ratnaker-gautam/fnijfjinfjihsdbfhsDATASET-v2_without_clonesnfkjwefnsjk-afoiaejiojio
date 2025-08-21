//GPT-4o-mini DATASET v1.0 Category: Browser Plugin ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>
#include <string.h>

#define MAX_URL_LENGTH 256
#define MAX_URLS 100

typedef struct {
    char url[MAX_URL_LENGTH];
} Page;

typedef struct {
    Page pages[MAX_URLS];
    int visit_count[MAX_URLS];
    int total_pages;
    pthread_mutex_t lock;
} PageCounter;

PageCounter page_counter;

void *count_visits(void *arg) {
    while (1) {
        pthread_mutex_lock(&page_counter.lock);
        for (int i = 0; i < page_counter.total_pages; i++) {
            page_counter.visit_count[i]++;
        }
        pthread_mutex_unlock(&page_counter.lock);
        sleep(5); // Simulate some work every 5 seconds
    }
    return NULL;
}

void initialize_page_counter() {
    page_counter.total_pages = 0;
    pthread_mutex_init(&page_counter.lock, NULL);
}

void add_page(const char *url) {
    pthread_mutex_lock(&page_counter.lock);
    if (page_counter.total_pages < MAX_URLS) {
        strncpy(page_counter.pages[page_counter.total_pages].url, url, MAX_URL_LENGTH);
        page_counter.visit_count[page_counter.total_pages] = 0;
        page_counter.total_pages++;
    } else {
        printf("Max URL limit reached. Cannot add more pages.\n");
    }
    pthread_mutex_unlock(&page_counter.lock);
}

void show_visits() {
    pthread_mutex_lock(&page_counter.lock);
    for (int i = 0; i < page_counter.total_pages; i++) {
        printf("URL: %s, Visits: %d\n", page_counter.pages[i].url, page_counter.visit_count[i]);
    }
    pthread_mutex_unlock(&page_counter.lock);
}

int main() {
    pthread_t thread_id;

    initialize_page_counter();

    // Adding some pages to monitor
    add_page("http://example.com");
    add_page("http://example.org");
    add_page("http://example.net");

    // Create a thread to count visits
    if (pthread_create(&thread_id, NULL, count_visits, NULL) != 0) {
        fprintf(stderr, "Error creating thread\n");
        return 1;
    }

    // Simple command-line interface to show visits
    char command[10];
    while (1) {
        printf("Enter 'show' to see visits or 'exit' to quit: ");
        scanf("%s", command);
        if (strcmp(command, "show") == 0) {
            show_visits();
        } else if (strcmp(command, "exit") == 0) {
            break;
        } else {
            printf("Unknown command!\n");
        }
    }

    // Cleanup
    pthread_cancel(thread_id);
    pthread_join(thread_id, NULL);
    pthread_mutex_destroy(&page_counter.lock);

    return 0;
}