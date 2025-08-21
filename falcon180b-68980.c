//Falcon-180B DATASET v1.0 Category: Website Uptime Monitor ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <curl/curl.h>
#include <string.h>
#include <time.h>
#include <pthread.h>

#define CHECK_INTERVAL 60 // seconds

// Callback function to handle HTTP response data
size_t WriteCallback(void *contents, size_t size, size_t nmemb, void *userp) {
    size_t realsize = size * nmemb;
    char *buffer = (char *) malloc(realsize + 1);
    if (buffer == NULL) {
        fprintf(stderr, "Failed to allocate memory\n");
        return 0;
    }
    memcpy(buffer, contents, realsize);
    buffer[realsize] = '\0';
    printf("%s", buffer);
    free(buffer);
    return realsize;
}

// Function to check website uptime
void *check_website_uptime(void *arg) {
    char url[100];
    strcpy(url, "http://www.example.com"); // Replace with your website URL
    CURL *curl;
    CURLcode res;

    curl_global_init(CURL_GLOBAL_DEFAULT);
    curl = curl_easy_init();

    if (curl) {
        curl_easy_setopt(curl, CURLOPT_URL, url);
        curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, WriteCallback);
        res = curl_easy_perform(curl);

        if (res!= CURLE_OK) {
            fprintf(stderr, "curl_easy_perform() failed: %s\n",
                    curl_easy_strerror(res));
        } else {
            printf("Website is up and running!\n");
        }

        curl_easy_cleanup(curl);
    }

    curl_global_cleanup();
    pthread_exit(0);
}

int main() {
    pthread_t thread_id;
    int rc;

    rc = pthread_create(&thread_id, NULL, check_website_uptime, NULL);
    if (rc) {
        fprintf(stderr, "Error: Unable to create thread, %d\n", rc);
        exit(1);
    }

    while (1) {
        sleep(CHECK_INTERVAL);
    }

    return 0;
}