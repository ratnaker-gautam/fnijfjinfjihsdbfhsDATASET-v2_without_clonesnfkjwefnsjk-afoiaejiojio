//GPT-4o-mini DATASET v1.0 Category: Website Uptime Monitor ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <curl/curl.h>
#include <time.h>

#define MAX_URLS 100
#define MAX_URL_LENGTH 255
#define TIME_INTERVAL 60 // check every 60 seconds

typedef struct {
    char url[MAX_URL_LENGTH];
    int status_code;
    time_t last_checked;
} Website;

void check_website(Website *website) {
    CURL *curl;
    CURLcode res;
    
    curl = curl_easy_init();
    if(curl) {
        curl_easy_setopt(curl, CURLOPT_URL, website->url);
        curl_easy_setopt(curl, CURLOPT_NOBODY, 1L); // we don't need the body
        curl_easy_setopt(curl, CURLOPT_FAILONERROR, 1L);
        
        // Perform the request
        res = curl_easy_perform(curl);

        // Check the response
        if(res == CURLE_OK) {
            long response_code;
            curl_easy_getinfo(curl, CURLINFO_RESPONSE_CODE, &response_code);
            website->status_code = (int)response_code;
        } else {
            website->status_code = -1; // Error occurred
        }
        
        website->last_checked = time(NULL); // Update last checked time
        curl_easy_cleanup(curl);
    }
}

void print_status(const Website *website) {
    char time_str[100];
    strftime(time_str, sizeof(time_str), "%Y-%m-%d %H:%M:%S", localtime(&website->last_checked));

    if (website->status_code == 200) {
        printf("[%s] Website: %s is UP (Status Code: %d)\n", time_str, website->url, website->status_code);
    } else if (website->status_code == -1) {
        printf("[%s] Website: %s is DOWN (Could not connect)\n", time_str, website->url);
    } else {
        printf("[%s] Website: %s is DOWN (Status Code: %d)\n", time_str, website->url, website->status_code);
    }
}

void load_websites(Website *websites, int *count) {
    FILE *file = fopen("websites.txt", "r");
    if (file == NULL) {
        fprintf(stderr, "Could not open websites.txt for reading.\n");
        exit(EXIT_FAILURE);
    }

    *count = 0;
    while (*count < MAX_URLS && fgets(websites[*count].url, MAX_URL_LENGTH, file) != NULL) {
        // Remove newline character
        websites[*count].url[strcspn(websites[*count].url, "\n")] = '\0';
        websites[*count].status_code = 0; // Initialize status code
        (*count)++;
    }

    fclose(file);
}

int main() {
    Website websites[MAX_URLS];
    int count;

    load_websites(websites, &count);

    printf("Sherlock Holmes Website Uptime Monitor\n");
    printf("---------------------------------------\n");
    
    while (1) {
        for (int i = 0; i < count; ++i) {
            check_website(&websites[i]);
            print_status(&websites[i]);
        }
        
        printf("\nNext check in %d seconds...\n", TIME_INTERVAL);
        sleep(TIME_INTERVAL);
    }

    return 0;
}