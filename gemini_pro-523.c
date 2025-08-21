//GEMINI-pro DATASET v1.0 Category: Website Uptime Monitor ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#define MAX_URLS 10
#define MAX_URL_LENGTH 100
#define MAX_STATUS_LENGTH 10

typedef struct {
    char url[MAX_URL_LENGTH];
    char status[MAX_STATUS_LENGTH];
    int last_check_time;
} url_info;

url_info urls[MAX_URLS];
int num_urls = 0;

void add_url(char *url) {
    if (num_urls >= MAX_URLS) {
        printf("Error: Too many URLs.\n");
        return;
    }

    strcpy(urls[num_urls].url, url);
    urls[num_urls].last_check_time = time(NULL);
    num_urls++;
}

void check_urls() {
    for (int i = 0; i < num_urls; i++) {
        // Check the URL and update the status
        // ...

        urls[i].last_check_time = time(NULL);
    }
}

void print_report() {
    printf("URL Status Report\n");
    printf("---------------------\n");
    for (int i = 0; i < num_urls; i++) {
        printf("%s: %s\n", urls[i].url, urls[i].status);
    }
}

int main() {
    // Add some sample URLs
    add_url("www.example.com");
    add_url("www.google.com");
    add_url("www.facebook.com");

    // Check the URLs every 60 seconds
    while (1) {
        check_urls();
        print_report();
        sleep(60);
    }

    return 0;
}