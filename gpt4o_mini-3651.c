//GPT-4o-mini DATASET v1.0 Category: Website Uptime Monitor ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <curl/curl.h>

#define MAX_URL_LENGTH 256
#define SLEEP_INTERVAL 10

void check_website_status(const char *url);

int main()
{
    char url[MAX_URL_LENGTH];

    printf("Welcome to the Retro Website Uptime Monitor!\n");
    printf("Enter the URL of the website to monitor (including http/https):\n");
    
    fgets(url, MAX_URL_LENGTH, stdin);
    
    // Remove trailing newline character from fgets
    size_t len = strlen(url);
    if (len > 0 && url[len - 1] == '\n') {
        url[len - 1] = '\0';
    }

    printf("Monitoring the status of %s every %d seconds...\n", url, SLEEP_INTERVAL);
    
    while (1) {
        check_website_status(url);
        sleep(SLEEP_INTERVAL);
    }

    return 0;
}

void check_website_status(const char *url)
{
    CURL *curl;
    CURLcode res;

    curl = curl_easy_init();
    if(curl) {
        curl_easy_setopt(curl, CURLOPT_URL, url);
        curl_easy_setopt(curl, CURLOPT_NOBODY, 1L); 
        curl_easy_setopt(curl, CURLOPT_TIMEOUT, 5L); 

        res = curl_easy_perform(curl);
        
        if(res == CURLE_OK) {
            long response_code;
            curl_easy_getinfo(curl, CURLINFO_RESPONSE_CODE, &response_code);
            if (response_code == 200) {
                printf(">>> %s is UP (HTTP %ld)\n", url, response_code);
            } else {
                printf(">>> %s is DOWN (HTTP %ld)\n", url, response_code);
            }
        } else {
            printf(">>> %s is DOWN (Error: %s)\n", url, curl_easy_strerror(res));
        }

        curl_easy_cleanup(curl);
    } else {
        fprintf(stderr, "Failed to initialize CURL!\n");
    }
}