//GPT-4o-mini DATASET v1.0 Category: Website Uptime Monitor ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <curl/curl.h>

typedef struct {
    char *url;
    int status;
} Website;

void check_website(Website *site) {
    CURL *curl;
    CURLcode res;

    curl = curl_easy_init();
    if(curl) {
        curl_easy_setopt(curl, CURLOPT_URL, site->url);
        curl_easy_setopt(curl, CURLOPT_NOBODY, 1L); // Use HEAD request
        res = curl_easy_perform(curl);
        if(res != CURLE_OK) {
            printf("Oh woe! Could not reach %s: %s\n", site->url, curl_easy_strerror(res));
            site->status = 0; // Down
        } else {
            long response_code;
            curl_easy_getinfo(curl, CURLINFO_RESPONSE_CODE, &response_code);
            if (response_code == 200) {
                printf("Oh, sweet success! The website %s is alive!\n", site->url);
                site->status = 1; // Up
            } else {
                printf("Alas! The website %s returned a response code of %ld.\n", site->url, response_code);
                site->status = 0; // Down
            }
        }
        curl_easy_cleanup(curl);
    } else {
        printf("Oh tragic fate! Unable to initialize CURL for %s.\n", site->url);
    }
}

int main() {
    Website romeo;
    romeo.url = "http://www.example.com"; // A fabled domain from the past

    printf("In fair Verona, where we set our scene...\n");

    while(1) {
        printf("\nChecking the fate of our beloved site: %s\n", romeo.url);
        check_website(&romeo);
        sleep(10);  // Gentle pause between our watchful glances, a tender 10 seconds
    }

    return 0;
}