//GPT-4o-mini DATASET v1.0 Category: Browser Plugin ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <curl/curl.h>
#include <time.h>
#include <unistd.h>

#define USER_AGENT "C Browser Plugin v0.1"
#define TIMEOUT 10
#define LOG_FILE "plugin_log.txt"
#define URL_BUFFER 2048

// Function to perform GET request to the specified URL
size_t WriteCallback(void *contents, size_t size, size_t nmemb, void *userp) {
    strcat(userp, contents);
    return size * nmemb;
}

void log_message(const char *message) {
    FILE *logfile = fopen(LOG_FILE, "a");
    if (logfile) {
        time_t now;
        time(&now);
        fprintf(logfile, "%s: %s\n", ctime(&now), message);
        fclose(logfile);
    } else {
        perror("Unable to open log file");
    }
}

void fetch_url(const char *url) {
    CURL *curl;
    CURLcode res;
    char response[URL_BUFFER] = "";

    curl_global_init(CURL_GLOBAL_DEFAULT);
    curl = curl_easy_init();
    
    if (curl) {
        curl_easy_setopt(curl, CURLOPT_URL, url);
        curl_easy_setopt(curl, CURLOPT_USERAGENT, USER_AGENT);
        curl_easy_setopt(curl, CURLOPT_TIMEOUT, TIMEOUT);
        curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, WriteCallback);
        curl_easy_setopt(curl, CURLOPT_WRITEDATA, response);
        
        res = curl_easy_perform(curl);

        if (res != CURLE_OK) {
            char log_message_buffer[100];
            snprintf(log_message_buffer, 100, "curl_easy_perform() failed: %s", curl_easy_strerror(res));
            log_message(log_message_buffer);
        } else {
            log_message("Fetched URL successfully!");
            printf("Response from %s\n", url);
            printf("%s\n", response);
        }
        
        curl_easy_cleanup(curl);
    } else {
        log_message("Failed to initialize CURL");
    }
    
    curl_global_cleanup();
}

int main() {
    char url[URL_BUFFER];

    // Initial greeting
    printf("Welcome to the C Browser Plugin!\n");
    printf("This is a simple plugin to fetch and log URLs.\n");

    while (1) {
        printf("\nEnter a URL to fetch (or type 'exit' to quit): ");
        fgets(url, URL_BUFFER, stdin);
        
        // Remove newline character from input
        size_t len = strlen(url);
        if (len > 0 && url[len - 1] == '\n') {
            url[len - 1] = '\0';
        }

        // Exit condition
        if (strcmp(url, "exit") == 0) {
            printf("Exiting the plugin. Goodbye!\n");
            break;
        }

        // Log the URL fetching attempt
        log_message("Attempting to fetch URL");
        
        // Call fetch_url function
        fetch_url(url);
    }

    return 0;
}