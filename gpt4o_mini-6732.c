//GPT-4o-mini DATASET v1.0 Category: Website Uptime Monitor ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <curl/curl.h>
#include <time.h>

#define URL "http://example.com"
#define SLEEP_TIME 10
#define MAX_ATTEMPTS 5

typedef struct {
    char *url;
    int status;
    time_t last_checked;
} Website;

void check_website(Website *website) {
    CURL *curl;
    CURLcode res;

    curl = curl_easy_init();
    if(curl) {
        curl_easy_setopt(curl, CURLOPT_URL, website->url);
        curl_easy_setopt(curl, CURLOPT_NOBODY, 1L); // We don't need the body
        curl_easy_perform(curl);
        curl_easy_getinfo(curl, CURLINFO_RESPONSE_CODE, &website->status);
        website->last_checked = time(NULL);
        curl_easy_cleanup(curl);
    } else {
        printf("OMG! Failed to initialize cURL! What do I do now? 🤯\n");
    }
}

void display_uptime_status(Website *website) {
    printf("Checking %s... ", website->url);
    printf("Status: %d ", website->status);
    
    if (website->status >= 200 && website->status < 300) {
        printf("🔵 Website is UP! 😃 Last checked at %s", ctime(&website->last_checked));
    } else {
        printf("🔴 Oh no! Website is DOWN! 😱 Last checked at %s", ctime(&website->last_checked));
    }
}

int main() {
    Website my_website = {URL, 0, 0};

    printf("🚀 Welcome to the Uptime Monitor! Let’s see if the world hasn’t collapsed yet!\n");

    for (int i = 0; i < MAX_ATTEMPTS; i++) {
        printf("⏳ Attempt %d...\n", i + 1);
        check_website(&my_website);
        display_uptime_status(&my_website);
        printf("😮 Taking a breath before the next check...\n");
        sleep(SLEEP_TIME);
    }

    printf("👋 All done! Fingers crossed the internet is still standing!\n");
    
    return 0;
}