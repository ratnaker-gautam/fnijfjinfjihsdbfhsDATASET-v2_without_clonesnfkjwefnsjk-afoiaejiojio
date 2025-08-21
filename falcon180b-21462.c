//Falcon-180B DATASET v1.0 Category: Website Uptime Monitor ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <curl/curl.h>

// Function to print the response body
size_t WriteCallback(void* contents, size_t size, size_t nmemb, void* userp) {
    size_t realsize = size * nmemb;
    char* response = (char*)malloc(realsize + 1);
    memcpy(response, contents, realsize);
    response[realsize] = 0;
    printf("%s", response);
    free(response);
    return realsize;
}

// Function to print the response headers
void HeaderCallback(void* buffer, size_t size, size_t nitems, void* userp) {
    for (int i = 0; i < nitems; i++) {
        printf("%s\n", buffer + i * size);
    }
}

// Function to check if the website is up
int CheckWebsite(char* url) {
    CURL* curl;
    CURLcode res;
    curl_global_init(CURL_GLOBAL_DEFAULT);
    curl = curl_easy_init();
    if (curl) {
        curl_easy_setopt(curl, CURLOPT_URL, url);
        curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, WriteCallback);
        curl_easy_setopt(curl, CURLOPT_WRITEDATA, NULL);
        curl_easy_setopt(curl, CURLOPT_CUSTOMREQUEST, "HEAD");
        curl_easy_setopt(curl, CURLOPT_NOPROGRESS, 0L);
        curl_easy_setopt(curl, CURLOPT_PROGRESSFUNCTION, NULL);
        curl_easy_setopt(curl, CURLOPT_PROGRESSDATA, NULL);
        curl_easy_setopt(curl, CURLOPT_HEADERFUNCTION, HeaderCallback);
        curl_easy_setopt(curl, CURLOPT_HEADERDATA, NULL);
        res = curl_easy_perform(curl);
        if (res == CURLE_OK) {
            return 1;
        } else {
            printf("Error: %s\n", curl_easy_strerror(res));
            return 0;
        }
    } else {
        printf("Error: Failed to initialize curl\n");
        return 0;
    }
}

// Function to print the usage instructions
void PrintUsage() {
    printf("Usage:./website_monitor <url>\n");
    printf("  <url> - The website URL to monitor\n");
}

// Main function
int main(int argc, char** argv) {
    if (argc!= 2) {
        PrintUsage();
        return 1;
    }
    char* url = argv[1];
    int is_up = CheckWebsite(url);
    if (is_up) {
        printf("The website is up.\n");
    } else {
        printf("The website is down.\n");
    }
    return 0;
}