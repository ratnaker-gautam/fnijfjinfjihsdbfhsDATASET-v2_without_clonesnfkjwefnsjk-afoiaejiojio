//GPT-4o-mini DATASET v1.0 Category: Browser Plugin ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#define MAX_URL_LENGTH 2048
#define MAX_URLS 100

typedef struct {
    char url[MAX_URL_LENGTH];
    int count;
} URLRecord;

static URLRecord urlRecords[MAX_URLS];
static int totalUrls = 0;

bool log_url_visit(const char *url) {
    for (int i = 0; i < totalUrls; i++) {
        if (strcmp(urlRecords[i].url, url) == 0) {
            urlRecords[i].count++;
            return true;
        }
    }

    if (totalUrls < MAX_URLS) {
        strncpy(urlRecords[totalUrls].url, url, MAX_URL_LENGTH);
        urlRecords[totalUrls].url[MAX_URL_LENGTH - 1] = '\0'; // Ensure null terminator
        urlRecords[totalUrls].count = 1;
        totalUrls++;
        return true;
    }

    return false; // No more space for new URLs
}

void print_url_visits() {
    printf("Visited URLs:\n");
    for (int i = 0; i < totalUrls; i++) {
        printf("URL: %s - Count: %d\n", urlRecords[i].url, urlRecords[i].count);
    }
}

void clear_logs() {
    totalUrls = 0;
    printf("Cleared URL visit logs.\n");
}

void simulate_browser_activity() {
    const char *urlsToVisit[] = {
        "http://example.com",
        "http://example.com/page1",
        "http://example.com",
        "http://anotherdomain.com",
        "http://example.com/page1",
        "http://example.com/somepage",
        "http://example.com",
    };
    size_t numberOfVisits = sizeof(urlsToVisit) / sizeof(urlsToVisit[0]);

    for (size_t i = 0; i < numberOfVisits; i++) {
        log_url_visit(urlsToVisit[i]);
    }
}

int main() {
    printf("Initial URL visit logging.\n");
    simulate_browser_activity();
    print_url_visits();

    printf("Clearing logs...\n");
    clear_logs();
    
    printf("Logging again after clearing.\n");
    simulate_browser_activity();
    print_url_visits();

    return 0;
}