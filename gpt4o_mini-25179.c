//GPT-4o-mini DATASET v1.0 Category: Website Uptime Monitor ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <curl/curl.h>
#include <time.h>

#define MAX_URLS 10

void check_website(const char *url) {
    CURL *curl;
    CURLcode res;
    long response_code;

    curl_global_init(CURL_GLOBAL_DEFAULT);
    curl = curl_easy_init();

    if(curl) {
        curl_easy_setopt(curl, CURLOPT_URL, url);
        curl_easy_setopt(curl, CURLOPT_NOBODY, 1L);  // We only want to check the HTTP status
        res = curl_easy_perform(curl);

        if(res == CURLE_OK) {
            curl_easy_getinfo(curl, CURLINFO_RESPONSE_CODE, &response_code);
            if(response_code >= 200 && response_code < 400) {
                printf("🎉 Website %s is UP! (HTTP Status: %ld)\n", url, response_code);
            } else {
                printf("🚨 Website %s is DOWN! (HTTP Status: %ld)\n", url, response_code);
            }
        } else {
            fprintf(stderr, "Error! Failed to check %s: %s\n", url, curl_easy_strerror(res));
        }

        curl_easy_cleanup(curl);
    }

    curl_global_cleanup();
}

int main(int argc, char *argv[]) {
    if(argc < 2) {
        printf("Usage: %s <url1> <url2> ... <urlN>\n", argv[0]);
        return 1;
    }

    printf("🔥 Welcome to the Website Uptime Monitor! 🔥\n");
    printf("Checking the status of your favorite websites...\n\n");
    
    while(1) {
        for(int i = 1; i < argc; i++) {
            check_website(argv[i]);
            sleep(3);  // Sleep for 3 seconds between checks
        }
        printf("\nChecking again in 10 seconds...\n");
        sleep(10);  // Wait 10 seconds before checking again
    }

    return 0;
}