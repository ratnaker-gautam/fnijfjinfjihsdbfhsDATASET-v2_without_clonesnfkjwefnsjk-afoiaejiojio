//GPT-4o-mini DATASET v1.0 Category: Website Uptime Monitor ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <curl/curl.h>
#include <time.h>

#define MAX_URLS 10
#define TIMEOUT 5
#define INTERVAL 10

typedef struct {
    char url[256];
    int is_up;
    time_t last_check;
} Website;

void print_header() {
    printf("+---------------------------------------------------+\n");
    printf("|               Website Uptime Monitor              |\n");
    printf("+---------------------------------------------------+\n");
}

size_t write_callback(void *ptr, size_t size, size_t nmemb, void *stream) {
    return size * nmemb;  // Discarding the output
}

void check_website(Website *site) {
    CURL *curl;
    CURLcode res;

    curl = curl_easy_init();
    if(curl) {
        curl_easy_setopt(curl, CURLOPT_URL, site->url);
        curl_easy_setopt(curl, CURLOPT_TIMEOUT, TIMEOUT);
        curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, write_callback);
        
        res = curl_easy_perform(curl);
        site->is_up = (res == CURLE_OK);
        site->last_check = time(NULL);
        
        if (site->is_up) {
            printf("SUCCESS: %s is UP\n", site->url);
        } else {
            printf("FAILURE: %s is DOWN\n", site->url);
        }

        curl_easy_cleanup(curl);
    }
}

void read_urls_from_file(const char *filename, Website *sites, int *count) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        fprintf(stderr, "Error opening file: %s\n", filename);
        exit(EXIT_FAILURE);
    }

    char line[256];
    *count = 0;
    
    while (fgets(line, sizeof(line), file) && *count < MAX_URLS) {
        strtok(line, "\n");  // Remove newline
        strcpy(sites[*count].url, line);
        sites[*count].is_up = 0;
        sites[*count].last_check = 0;
        (*count)++;
    }
    
    fclose(file);
}

void monitor_websites(Website *sites, int count) {
    while (1) {
        for (int i = 0; i < count; i++) {
            check_website(&sites[i]);
        }
        
        printf("\nWaiting for the next check in %d seconds...\n", INTERVAL);
        sleep(INTERVAL);
    }
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <url_list.txt>\n", argv[0]);
        return EXIT_FAILURE;
    }
    
    Website sites[MAX_URLS];
    int site_count = 0;

    print_header();
    read_urls_from_file(argv[1], sites, &site_count);
    monitor_websites(sites, site_count);
    
    return EXIT_SUCCESS;
}