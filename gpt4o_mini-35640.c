//GPT-4o-mini DATASET v1.0 Category: Website Uptime Monitor ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <curl/curl.h>
#include <time.h>

#define MAX_URLS 100
#define RESULTS_FILE "uptime_results.txt"

void check_url(const char *url, FILE *output_file) {
    CURL *curl;
    CURLcode res;
    long response_code;

    curl = curl_easy_init();
    if(curl) {
        curl_easy_setopt(curl, CURLOPT_URL, url);
        curl_easy_setopt(curl, CURLOPT_NOBODY, 1L); // we only want the response code
        res = curl_easy_perform(curl);

        // Check for errors
        if(res != CURLE_OK) {
            fprintf(output_file, "Error checking %s: %s\n", url, curl_easy_strerror(res));
        } else {
            curl_easy_getinfo(curl, CURLINFO_RESPONSE_CODE, &response_code);
            time_t now;
            time(&now);
            char *timestamp = ctime(&now);
            timestamp[strlen(timestamp) - 1] = '\0'; // Remove newline character

            if (response_code == 200) {
                fprintf(output_file, "[%s] %s is UP\n", timestamp, url);
            } else {
                fprintf(output_file, "[%s] %s is DOWN (Response Code: %ld)\n", timestamp, url, response_code);
            }
        }
        curl_easy_cleanup(curl);
    }
}

void read_urls(const char *filename, char urls[MAX_URLS][256], int *url_count) {
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        perror("Could not open URLs file");
        exit(EXIT_FAILURE);
    }

    *url_count = 0;
    while (fgets(urls[*url_count], sizeof(urls[0]), file) != NULL && *url_count < MAX_URLS) {
        size_t len = strlen(urls[*url_count]);
        if (len > 0 && urls[*url_count][len - 1] == '\n') {
            urls[*url_count][len - 1] = '\0'; // strip newline
        }
        (*url_count)++;
    }

    fclose(file);
}

void create_results_file() {
    FILE *file = fopen(RESULTS_FILE, "w");
    if (file == NULL) {
        perror("Could not create results file");
        exit(EXIT_FAILURE);
    }
    fclose(file);
}

int main() {
    char urls[MAX_URLS][256];
    int url_count = 0;
    
    create_results_file();
    
    read_urls("urls.txt", urls, &url_count);

    while (1) {
        FILE *output_file = fopen(RESULTS_FILE, "a");
        if (output_file == NULL) {
            perror("Could not open results file");
            exit(EXIT_FAILURE);
        }

        printf("Checking URLs...\n");
        for (int i = 0; i < url_count; i++) {
            check_url(urls[i], output_file);
        }

        fclose(output_file);

        // Wait for 60 seconds before checking again
        sleep(60);
    }

    return 0;
}