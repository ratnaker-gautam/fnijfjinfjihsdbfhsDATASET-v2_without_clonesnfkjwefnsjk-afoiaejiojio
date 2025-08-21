//GPT-4o-mini DATASET v1.0 Category: Website Uptime Monitor ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <curl/curl.h>
#include <string.h>
#include <time.h>
#include <unistd.h>

#define MAX_URLS 10
#define CHECK_INTERVAL 10 // seconds

void log_message(const char *message) {
    FILE *logfile = fopen("uptime_log.txt", "a");
    if (logfile) {
        time_t now = time(NULL);
        fprintf(logfile, "[%s] %s\n", ctime(&now), message);
        fclose(logfile);
    }
}

void check_website(const char *url) {
    CURL *curl;
    CURLcode res;

    curl = curl_easy_init();
    if(curl) {
        curl_easy_setopt(curl, CURLOPT_URL, url);
        curl_easy_setopt(curl, CURLOPT_NOBODY, 1L); // we only want the headers
        res = curl_easy_perform(curl);
        
        if(res == CURLE_OK) {
            long response_code;
            curl_easy_getinfo(curl, CURLINFO_RESPONSE_CODE, &response_code);

            if (response_code == 200) {
                printf("🌟 The website %s is UP! 🌟\n", url);
                log_message("Website is UP.");
            } else {
                printf("🌈 The website %s returned status code: %ld. Might be down 😱\n", url, response_code);
                log_message("Website might be DOWN.");
            }
        } else {
            printf("😔 Could not reach %s: %s\n", url, curl_easy_strerror(res));
            log_message("Could not reach website.");
        }
        
        curl_easy_cleanup(curl);
    }
}

int main() {
    char *urls[MAX_URLS];
    int url_count = 0;
    char buffer[256];

    printf("Welcome to the Grateful Website Uptime Monitor!\n");
    printf("Please enter up to %d URLs to monitor (enter 'exit' to finish):\n", MAX_URLS);
    
    while (url_count < MAX_URLS) {
        printf("Enter URL %d: ", url_count + 1);
        fgets(buffer, sizeof(buffer), stdin);
        
        // Remove newline character
        buffer[strcspn(buffer, "\n")] = 0; 
        
        if (strcmp(buffer, "exit") == 0) {
            break;
        }
        
        urls[url_count] = strdup(buffer);
        url_count++;
    }

    printf("\nThank you for providing the URLs! We will now start monitoring them every %d seconds.\n", CHECK_INTERVAL);
    
    while (1) {
        for (int i = 0; i < url_count; i++) {
            check_website(urls[i]);
        }
        sleep(CHECK_INTERVAL);
    }

    // Free allocated memory
    for (int i = 0; i < url_count; i++) {
        free(urls[i]);
    }

    return 0;
}