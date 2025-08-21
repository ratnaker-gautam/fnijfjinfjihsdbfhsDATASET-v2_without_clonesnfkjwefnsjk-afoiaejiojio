//GPT-4o-mini DATASET v1.0 Category: Browser Plugin ; Style: introspective
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_WEBSITES 100
#define URL_LENGTH 256

typedef struct {
    char url[URL_LENGTH];
    time_t start_time;
    time_t total_time;
    int visit_count;
} WebsiteTracker;

WebsiteTracker website_data[MAX_WEBSITES];
int website_count = 0;

void initialize_tracker() {
    for (int i = 0; i < MAX_WEBSITES; i++) {
        website_data[i].url[0] = '\0';
        website_data[i].start_time = 0;
        website_data[i].total_time = 0;
        website_data[i].visit_count = 0;
    }
}

int find_website(const char *url) {
    for (int i = 0; i < website_count; i++) {
        if (strcmp(website_data[i].url, url) == 0) {
            return i;
        }
    }
    return -1;
}

void track_start(const char *url) {
    int index = find_website(url);
    if (index == -1 && website_count < MAX_WEBSITES) {
        index = website_count++;
        strcpy(website_data[index].url, url);
    }
    website_data[index].start_time = time(NULL);
    website_data[index].visit_count++;
}

void track_end(const char *url) {
    int index = find_website(url);
    if (index != -1) {
        time_t end_time = time(NULL);
        website_data[index].total_time += difftime(end_time, website_data[index].start_time);
        website_data[index].start_time = 0; // Reset start time
    }
}

void print_usage_statistics() {
    printf("Website Usage Statistics:\n");
    printf("-------------------------------------------------\n");
    printf("| %-30s | %-10s | %-12s | %-10s |\n", "URL", "Visits", "Total Time", "Avg Time");
    printf("-------------------------------------------------\n");
    
    for (int i = 0; i < website_count; i++) {
        if (website_data[i].visit_count > 0) {
            double average_time = (double)website_data[i].total_time / website_data[i].visit_count;
            printf("| %-30s | %-10d | %-12ld | %-10.2lf |\n", 
                   website_data[i].url, 
                   website_data[i].visit_count, 
                   website_data[i].total_time, 
                   average_time);
        }
    }
    printf("-------------------------------------------------\n");
}

int main() {
    initialize_tracker();

    // Simulate user browsing
    track_start("https://example.com");
    sleep(2); // Simulating 2 seconds spent on the website
    track_end("https://example.com");

    track_start("https://openai.com");
    sleep(3); // Simulating 3 seconds spent on another website
    track_end("https://openai.com");

    track_start("https://example.com");
    sleep(4); // Simulating 4 more seconds on the first website
    track_end("https://example.com");

    print_usage_statistics();

    return 0;
}