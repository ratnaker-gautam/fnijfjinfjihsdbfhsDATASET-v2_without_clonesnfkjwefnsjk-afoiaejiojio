//GPT-4o-mini DATASET v1.0 Category: Website Uptime Monitor ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <curl/curl.h>

#define MAX_URLS 100
#define USER_AGENT "Uptime Monitor v1.0"
#define TIMEOUT 5L

// Function to write the response data
size_t write_callback(void *ptr, size_t size, size_t nmemb, void *userdata) {
    return size * nmemb; // Ignore the response data
}

// Function to check a single URL's uptime
int check_url(const char *url) {
    CURL *curl;
    CURLcode res;
    long http_code = 0;
    curl_global_init(CURL_GLOBAL_DEFAULT);
    curl = curl_easy_init();

    if(curl) {
        curl_easy_setopt(curl, CURLOPT_URL, url);
        curl_easy_setopt(curl, CURLOPT_USERAGENT, USER_AGENT);
        curl_easy_setopt(curl, CURLOPT_TIMEOUT, TIMEOUT);
        curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, write_callback);
        
        // Perform the request
        res = curl_easy_perform(curl);
        
        // Check for errors
        if(res != CURLE_OK) {
            fprintf(stderr, "curl_easy_perform() failed: %s\n", curl_easy_strerror(res));
            curl_easy_cleanup(curl);
            curl_global_cleanup();
            return -1; // Failed to connect
        }

        // Get the HTTP response code
        curl_easy_getinfo(curl, CURLINFO_RESPONSE_CODE, &http_code);
        curl_easy_cleanup(curl);
        curl_global_cleanup();
        
        return http_code; // Return the HTTP status code
    }
    
    return -1; // Failed to initialize curl
}

// Function to print the result to the console
void print_result(const char *url, int status_code) {
    if(status_code >= 200 && status_code < 300) {
        printf("[%s] is UP (HTTP Status: %ld)\n", url, (long)status_code);
    } 
    else if (status_code == 0) {
        printf("[%s] is DOWN (could not connect)\n", url);
    } 
    else {
        printf("[%s] returned HTTP Status: %ld\n", url, (long)status_code);
    }
}

// Main function to monitor a list of URLs
int main(int argc, char *argv[]) {
    if(argc < 2) {
        fprintf(stderr, "Usage: %s <url1> <url2> ... <urlN>\n", argv[0]);
        return EXIT_FAILURE;
    }

    char *urls[MAX_URLS];
    int url_count = argc - 1;

    // Store URLs from command-line arguments
    for(int i = 0; i < url_count; i++) {
        urls[i] = argv[i + 1];
    }

    // Monitor the URLs
    while(1) {
        printf("Monitoring URLs...\n");
        for(int i = 0; i < url_count; i++) {
            int status_code = check_url(urls[i]);
            print_result(urls[i], status_code);
        }
        sleep(10); // Sleep for 10 seconds before next check
        printf("\n");
    }

    return EXIT_SUCCESS; // This line will not be reached in this infinite loop
}