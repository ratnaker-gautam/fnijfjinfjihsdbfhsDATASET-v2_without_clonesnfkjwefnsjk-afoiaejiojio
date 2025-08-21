//GPT-4o-mini DATASET v1.0 Category: Website Uptime Monitor ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <curl/curl.h>
#include <pthread.h>
#include <time.h>

#define MAX_URLS 100
#define SLEEP_TIME 5 // seconds 

const char *urls[MAX_URLS];
int num_urls = 0;

typedef struct {
    const char *url;
    int status_code;
} MonitorResult;

void* monitor_url(void* arg) {
    MonitorResult *result = (MonitorResult*)arg;
    CURL *curl;
    CURLcode res;

    curl = curl_easy_init();
    if(curl) {
        curl_easy_setopt(curl, CURLOPT_URL, result->url);
        curl_easy_setopt(curl, CURLOPT_NOBODY, 1L); // Only need the header
        curl_easy_setopt(curl, CURLOPT_TIMEOUT, 10L); // Timeout after 10 seconds

        res = curl_easy_perform(curl);
        if(res != CURLE_OK) {
            fprintf(stderr, "curl_easy_perform() failed: %s\n", curl_easy_strerror(res));
            result->status_code = -1; // Connection error
        } else {
            long http_code = 0;
            curl_easy_getinfo(curl, CURLINFO_RESPONSE_CODE, &http_code);
            result->status_code = (int)http_code;
        }
        curl_easy_cleanup(curl);
    }
    return NULL;
}

void log_result(const char* url, int status_code) {
    FILE *log_file = fopen("uptime_log.txt", "a");
    if (log_file) {
        time_t now = time(NULL);
        char* time_str = ctime(&now);
        
        // Remove newline character from time string
        time_str[strcspn(time_str, "\n")] = 0; 
        
        if (status_code == -1) {
            fprintf(log_file, "[%s] %s - Connection error\n", time_str, url);
        } else {
            fprintf(log_file, "[%s] %s - HTTP Status Code: %d\n", time_str, url, status_code);
        }
        fclose(log_file);
    } else {
        perror("Log file fopen error");
    }
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        fprintf(stderr, "Usage: %s <url1> <url2> ... <urlN>\n", argv[0]);
        return 1;
    }

    num_urls = argc - 1;
    for (int i = 0; i < num_urls; i++) {
        urls[i] = argv[i + 1];
    }

    pthread_t threads[MAX_URLS];
    MonitorResult results[MAX_URLS];

    while (1) {
        for (int i = 0; i < num_urls; i++) {
            results[i].url = urls[i];

            if (pthread_create(&threads[i], NULL, monitor_url, &results[i]) != 0) {
                fprintf(stderr, "Error creating thread for URL: %s\n", urls[i]);
            }
        }

        // Wait for all threads to complete
        for (int i = 0; i < num_urls; i++) {
            pthread_join(threads[i], NULL);
            log_result(urls[i], results[i].status_code);
        }

        sleep(SLEEP_TIME);
    }

    return 0;
}