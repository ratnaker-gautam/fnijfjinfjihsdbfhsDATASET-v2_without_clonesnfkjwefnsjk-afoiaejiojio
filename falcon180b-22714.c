//Falcon-180B DATASET v1.0 Category: Building a HTTP Client ; Style: recursive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <curl/curl.h>

// Function to initialize the CURL session
void init_curl() {
    curl_global_init(CURL_GLOBAL_DEFAULT);
}

// Function to cleanup the CURL session
void cleanup_curl() {
    curl_global_cleanup();
}

// Recursive function to send HTTP request
size_t write_data(void *ptr, size_t size, size_t nmemb, void *userp) {
    char *response = (char *)ptr;
    size_t response_size = size * nmemb;
    printf("%s", response);
    return response_size;
}

// Function to send HTTP request
int send_request(const char *url) {
    CURL *curl;
    CURLcode res;

    curl_global_init(CURL_GLOBAL_DEFAULT);
    curl = curl_easy_init();

    if(curl) {
        curl_easy_setopt(curl, CURLOPT_URL, url);
        curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, write_data);
        res = curl_easy_perform(curl);
        if(res!= CURLE_OK) {
            fprintf(stderr, "curl_easy_perform() failed: %s\n",
                    curl_easy_strerror(res));
        }
        curl_easy_cleanup(curl);
    }

    return res;
}

// Main function
int main() {
    init_curl();
    int res = send_request("http://www.example.com");
    if(res!= CURLE_OK) {
        fprintf(stderr, "send_request() failed: %s\n",
                curl_easy_strerror(res));
        return 1;
    }
    cleanup_curl();
    return 0;
}