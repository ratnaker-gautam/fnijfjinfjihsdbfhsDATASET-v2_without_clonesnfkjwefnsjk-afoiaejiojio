//Falcon-180B DATASET v1.0 Category: Website Uptime Monitor ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <curl/curl.h>

#define MAX_URL_LEN 1024
#define MAX_RESPONSE_LEN 1024

// Function to print error message and exit
void die(const char* msg) {
    fprintf(stderr, "Error: %s\n", msg);
    exit(1);
}

size_t WriteCallback(void* contents, size_t size, size_t nmemb, void* userp) {
    ((char*)userp)[strlen((char*)userp)] = '\0';
    return size * nmemb;
}

// Function to check if a website is up by sending a GET request and checking the response code
int check_website(const char* url) {
    CURL* curl;
    CURLcode res;
    char response[MAX_RESPONSE_LEN];
    response[0] = '\0';

    curl_global_init(CURL_GLOBAL_DEFAULT);
    curl = curl_easy_init();

    if (curl) {
        curl_easy_setopt(curl, CURLOPT_URL, url);
        curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, WriteCallback);
        curl_easy_setopt(curl, CURLOPT_WRITEDATA, &response);
        res = curl_easy_perform(curl);

        if (res == CURLE_OK) {
            int http_code = 0;
            curl_easy_getinfo(curl, CURLINFO_RESPONSE_CODE, &http_code);

            if (http_code >= 200 && http_code < 400) {
                printf("Website is up (%d)\n", http_code);
                return 1;
            } else {
                printf("Website is down (%d)\n", http_code);
                return 0;
            }
        } else {
            die("Failed to execute GET request");
        }

        curl_easy_cleanup(curl);
    } else {
        die("Failed to initialize curl");
    }

    return -1;
}

int main() {
    char url[MAX_URL_LEN];
    printf("Enter website URL: ");
    fgets(url, MAX_URL_LEN, stdin);

    int is_up = check_website(url);

    if (is_up == 1) {
        printf("The website is up and running.\n");
    } else if (is_up == 0) {
        printf("The website is down.\n");
    } else {
        printf("An error occurred while checking the website status.\n");
    }

    return 0;
}