//GPT-4o-mini DATASET v1.0 Category: Website Uptime Monitor ; Style: romantic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <time.h>
#include <curl/curl.h>

#define MAX_URLS 10
#define MAX_STR_LEN 100
#define TIME_INTERVAL 5

// A gentle structure, holding the URLs and their status
typedef struct {
    char url[MAX_STR_LEN];
    int status; // 200 for UP, 0 for DOWN
} SiteStatus;

// A book of heartbeats
SiteStatus sites[MAX_URLS];

// A wondrous function to check the status of the websites
int check_site_status(const char* url) {
    CURL *curl;
    CURLcode res;
    
    curl = curl_easy_init();
    if(curl) {
        curl_easy_setopt(curl, CURLOPT_URL, url);
        // We place no output anywhere, silent lover
        curl_easy_setopt(curl, CURLOPT_NOBODY, 1L);
        
        // The act of fetching
        res = curl_easy_perform(curl);
        curl_easy_cleanup(curl);
        
        // If success, return 200
        if(res == CURLE_OK) {
            long response_code;
            curl_easy_getinfo(curl, CURLINFO_RESPONSE_CODE, &response_code);
            return response_code == 200 ? 1 : 0; // return UP or DOWN
        } else {
            return 0; // The heart is heavy, the site is DOWN
        }
    }
    return 0; // Failed to check
}

// A function that sings the results to the world
void display_status() {
    printf("\n--- Website Uptime Monitor ---\n");
    for(int i = 0; i < MAX_URLS && strlen(sites[i].url) > 0; i++) {
        printf("Website: %s - Status: %s\n", sites[i].url, sites[i].status ? "UP" : "DOWN");
    }
    printf("------------------------------\n");
}

int main() {
    char input[MAX_STR_LEN];
    int count = 0;

    printf("Welcome to the Website Uptime Monitor - A Romantic Adventure!\n");
    
    // Polishing the love list
    while(count < MAX_URLS) {
        printf("Enter a URL to monitor (or type 'exit' to finish): ");
        fgets(input, sizeof(input), stdin);
        input[strcspn(input, "\n")] = 0;  // Remove the trailing newline

        if(strcmp(input, "exit") == 0) {
            break;
        }

        strcpy(sites[count].url, input);
        sites[count].status = 0;  // Initially setting their status as if they were uncertain
        count++;
    }
    
    // The clock of destiny ticks
    while(1) {
        // Each pulse brings knowledge
        for(int i = 0; i < count; i++) {
            sites[i].status = check_site_status(sites[i].url);
        }
        
        // Letting the world hear what the heart says
        display_status();
        
        // Sleep for a while to let love bloom
        sleep(TIME_INTERVAL);
    }
    
    return 0;
}