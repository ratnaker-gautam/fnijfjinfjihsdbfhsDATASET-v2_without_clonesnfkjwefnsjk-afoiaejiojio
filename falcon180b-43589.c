//Falcon-180B DATASET v1.0 Category: Website Uptime Monitor ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <curl/curl.h>
#include <errno.h>
#include <time.h>
#include <pthread.h>

// Callback function to handle the response
size_t WriteCallback(void* contents, size_t size, size_t nmemb, void* userp) {
    size_t realsize = size * nmemb;
    char* buffer = (char*)malloc(realsize + 1);
    if (buffer == NULL) {
        return 0;
    }
    memcpy(buffer, contents, realsize);
    buffer[realsize] = '\0';
    fprintf(stdout, "%s", buffer);
    free(buffer);
    return realsize;
}

void* CheckWebsite(void* arg) {
    char* url = (char*)arg;
    CURL* curl;
    CURLcode res;
    curl_global_init(CURL_GLOBAL_DEFAULT);
    curl = curl_easy_init();
    if (curl) {
        curl_easy_setopt(curl, CURLOPT_URL, url);
        curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, WriteCallback);
        curl_easy_setopt(curl, CURLOPT_NOPROGRESS, 0L);
        curl_easy_setopt(curl, CURLOPT_TIMEOUT_MS, 5000L);
        res = curl_easy_perform(curl);
        if (res!= CURLE_OK) {
            fprintf(stdout, "curl_easy_perform() failed: %s\n",
                    curl_easy_strerror(res));
        } else {
            fprintf(stdout, "Website is up and running.\n");
        }
        curl_easy_cleanup(curl);
    }
    curl_global_cleanup();
    pthread_exit(0);
}

int main() {
    pthread_t thread_id;
    char* url = "https://www.example.com";
    int rc;

    rc = pthread_create(&thread_id, NULL, CheckWebsite, (void*)url);
    if (rc) {
        fprintf(stderr, "Error: unable to start thread, %d\n", rc);
        exit(1);
    }

    pthread_join(thread_id, NULL);
    return 0;
}