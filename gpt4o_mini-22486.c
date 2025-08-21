//GPT-4o-mini DATASET v1.0 Category: Website Uptime Monitor ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <curl/curl.h>
#include <time.h>
#include <unistd.h>

#define MAX_URLS 100
#define LOG_FILE "uptime_log.txt"
#define CHECK_INTERVAL 60 // interval in seconds

// Function prototypes
void check_url(const char *url);
void log_status(const char *url, int status);
void load_urls(const char *filename, char urls[MAX_URLS][256], int *count);
int get_http_response_code(const char *url);

// Main function
int main(int argc, char *argv[]) {
    char urls[MAX_URLS][256];
    int url_count = 0;
    
    if (argc < 2) {
        fprintf(stderr, "Usage: %s <url_file>\n", argv[0]);
        return EXIT_FAILURE;
    }
    
    load_urls(argv[1], urls, &url_count);
    
    while (1) {
        for (int i = 0; i < url_count; i++) {
            check_url(urls[i]);
        }
        sleep(CHECK_INTERVAL);
    }
    
    return EXIT_SUCCESS;
}

// Function to check the URL status
void check_url(const char *url) {
    int status = get_http_response_code(url);
    log_status(url, status);
}

// Function to log the URL status
void log_status(const char *url, int status) {
    FILE *log_file = fopen(LOG_FILE, "a");
    if (log_file == NULL) {
        perror("Unable to open log file");
        return;
    }
    
    time_t now = time(NULL);
    char *timestamp = ctime(&now);
    timestamp[strlen(timestamp) - 1] = '\0'; // remove newline character

    if (status == 200) {
        fprintf(log_file, "[%s] %s is UP (HTTP %d)\n", timestamp, url, status);
    } else {
        fprintf(log_file, "[%s] %s is DOWN (HTTP %d)\n", timestamp, url, status);
    }

    fclose(log_file);
}

// Function to load URLs from a given file
void load_urls(const char *filename, char urls[MAX_URLS][256], int *count) {
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        perror("Unable to open URL file");
        exit(EXIT_FAILURE);
    }
    
    while (fgets(urls[*count], 256, file) && *count < MAX_URLS) {
        urls[*count][strcspn(urls[*count], "\n")] = 0; // Remove newline character
        (*count)++;
    }
    
    fclose(file);
}

// Function to get the HTTP response code for a given URL
int get_http_response_code(const char *url) {
    CURL *curl;
    CURLcode res;
    long http_code = 0;
    
    curl = curl_easy_init();
    if (curl) {
        curl_easy_setopt(curl, CURLOPT_URL, url);
        curl_easy_setopt(curl, CURLOPT_NOBODY, 1L); // We don't need the response body
        curl_easy_setopt(curl, CURLOPT_TIMEOUT, 10L); // timeout after 10 seconds
        
        res = curl_easy_perform(curl);
        if (res != CURLE_OK) {
            fprintf(stderr, "curl_easy_perform() failed: %s\n", curl_easy_strerror(res));
            http_code = -1;
        } else {
            curl_easy_getinfo(curl, CURLINFO_RESPONSE_CODE, &http_code);
        }
        
        curl_easy_cleanup(curl);
    }
    
    return http_code;
}