//GEMINI-pro DATASET v1.0 Category: Website Uptime Monitor ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>
#include <time.h>
#include <curl/curl.h>

#define URL_MAX_LEN 256
#define TIMEOUT 30
#define INTERVAL 600
#define MAX_DOWNTIME 3600

typedef struct website {
    char url[URL_MAX_LEN];
    bool is_up;
    time_t last_checked;
    time_t last_down;
    struct website *next;
} website_t;

typedef struct website_list {
    website_t *head;
    website_t *tail;
} website_list_t;

static website_list_t websites;

static void init_website_list() {
    websites.head = NULL;
    websites.tail = NULL;
}

static void add_website(const char *url) {
    website_t *new_website = malloc(sizeof(website_t));
    if (!new_website) {
        perror("malloc");
        exit(EXIT_FAILURE);
    }
    strncpy(new_website->url, url, URL_MAX_LEN - 1);
    new_website->url[URL_MAX_LEN - 1] = '\0';
    new_website->is_up = false;
    new_website->last_checked = 0;
    new_website->last_down = 0;
    new_website->next = NULL;
    if (!websites.head) {
        websites.head = new_website;
    } else {
        websites.tail->next = new_website;
    }
    websites.tail = new_website;
}

static void check_websites() {
    CURL *curl;
    CURLcode res;
    website_t *website;
    time_t now = time(NULL);
    
    curl = curl_easy_init();
    if (!curl) {
        perror("curl_easy_init");
        exit(EXIT_FAILURE);
    }
    curl_easy_setopt(curl, CURLOPT_TIMEOUT, TIMEOUT);
    curl_easy_setopt(curl, CURLOPT_CONNECTTIMEOUT, TIMEOUT);
    curl_easy_setopt(curl, CURLOPT_FORBID_REUSE, 1);
    curl_easy_setopt(curl, CURLOPT_FRESH_CONNECT, 1);
    
    for (website = websites.head; website; website = website->next) {
        if (now - website->last_checked >= INTERVAL) {
            website->last_checked = now;
            curl_easy_setopt(curl, CURLOPT_URL, website->url);
            res = curl_easy_perform(curl);
            if (res != CURLE_OK) {
                if (!website->is_up) {
                    website->last_down = now;
                }
                website->is_up = false;
            } else {
                if (website->is_up) {
                    website->last_down = 0;
                }
                website->is_up = true;
            }
        }
    }
    
    curl_easy_cleanup(curl);
}

static void print_website_list() {
    website_t *website;
    time_t now = time(NULL);
    printf("Website Uptime Monitor\n");
    printf("---------------------\n");
    for (website = websites.head; website; website = website->next) {
        printf("%s: ", website->url);
        if (website->is_up) {
            printf("UP  ");
        } else {
            printf("DOWN");
        }
        printf(" (last checked: %ld seconds ago, down since: %ld seconds ago)\n", now - website->last_checked, now - website->last_down);
    }
}

int main(int argc, char **argv) {
    init_website_list();
    add_website("https://google.com");
    add_website("https://facebook.com");
    add_website("https://twitter.com");
    
    while (1) {
        check_websites();
        print_website_list();
        sleep(INTERVAL);
    }
    
    return EXIT_SUCCESS;
}