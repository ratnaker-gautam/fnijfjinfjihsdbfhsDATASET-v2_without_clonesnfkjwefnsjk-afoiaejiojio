//GPT-4o-mini DATASET v1.0 Category: Website Uptime Monitor ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <curl/curl.h>
#include <time.h>

#define MAX_URLS 10
#define TIME_INTERVAL 10

typedef struct {
    char url[256];
    int status;
} Website;

void check_website(Website *website) {
    CURL *curl;
    CURLcode res;

    curl = curl_easy_init();
    if(curl) {
        curl_easy_setopt(curl, CURLOPT_URL, website->url);
        curl_easy_setopt(curl, CURLOPT_NOBODY, 1L); // Only get the HTTP response
        res = curl_easy_perform(curl);
        if(res != CURLE_OK) {
            fprintf(stderr, "curl_easy_perform() failed: %s\n", curl_easy_strerror(res));
            website->status = 0; // Down or unreachable
        } else {
            long http_response_code;
            curl_easy_getinfo(curl, CURLINFO_RESPONSE_CODE, &http_response_code);
            website->status = http_response_code == 200 ? 1 : 0; // Up if 200
        }
        curl_easy_cleanup(curl);
    }
}

void display_status(Website *websites, int count) {
    system("clear"); // Clear the console for fresh display
    printf("Website Uptime Monitor\n");
    printf("-------------------------------\n");
    for(int i = 0; i < count; i++) {
        if(websites[i].status == 1) {
            printf("✅ %s is UP!\n", websites[i].url);
        } else if(websites[i].status == 0) {
            printf("❌ %s is DOWN!\n", websites[i].url);
        } else {
            printf("⚠️ %s status unknown!\n", websites[i].url);
        }
    }
    printf("-------------------------------\n");
}

int main() {
    Website websites[MAX_URLS] = {
        {"http://example.com", -1},
        {"http://google.com", -1},
        {"http://nonexistentwebsite.tld", -1},
        {"http://github.com", -1},
        {"http://openai.com", -1},
        {"http://stackoverflow.com", -1},
        {"http://invalidwebsite123456.com", -1},
        {"http://reddit.com", -1},
        {"http://linux.org", -1},
        {"http://example.org", -1}
    };

    int count = 10; // We initialize with 10 websites
    
    while(1) {
        for(int i = 0; i < count; i++) {
            check_website(&websites[i]);
        }
        display_status(websites, count);
        sleep(TIME_INTERVAL); // Delay before the next check
    }

    return 0;
}