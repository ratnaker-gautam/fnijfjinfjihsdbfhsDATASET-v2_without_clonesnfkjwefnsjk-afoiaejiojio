//Falcon-180B DATASET v1.0 Category: Website Uptime Monitor ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <curl/curl.h>
#include <pthread.h>

#define MAX_URL_LEN 1024
#define MAX_RESPONSE_LEN 10240

// Callback function for writing response to file
size_t WriteCallback(void *contents, size_t size, size_t nmemb, void *userp) {
    FILE *fp = (FILE *)userp;
    return fwrite(contents, size, nmemb, fp);
}

// Function to check if URL is reachable
int CheckUrlReachability(const char *url) {
    CURL *curl;
    CURLcode res;
    FILE *fp;
    int reachable = 0;

    curl_global_init(CURL_GLOBAL_DEFAULT);
    curl = curl_easy_init();

    if(curl) {
        fp = fopen("response.txt", "wb");
        curl_easy_setopt(curl, CURLOPT_URL, url);
        curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, WriteCallback);
        curl_easy_setopt(curl, CURLOPT_WRITEDATA, fp);

        res = curl_easy_perform(curl);
        if(res == CURLE_OK) {
            reachable = 1;
        } else {
            fprintf(stderr, "curl_easy_perform() failed: %s\n",
                    curl_easy_strerror(res));
        }

        fclose(fp);
        curl_easy_cleanup(curl);
    }

    curl_global_cleanup();
    return reachable;
}

// Function to monitor website uptime at regular intervals
void *MonitorWebsite(void *arg) {
    const char *url = (const char *)arg;
    int reachable = 0;

    while(1) {
        sleep(60); // Check every minute
        reachable = CheckUrlReachability(url);

        if(reachable == 0) {
            printf("Website %s is down.\n", url);
        } else {
            printf("Website %s is up.\n", url);
        }
    }

    return NULL;
}

int main() {
    pthread_t thread_id;
    const char *url = "https://www.example.com";

    pthread_create(&thread_id, NULL, MonitorWebsite, (void *)url);

    while(1) {
        sleep(1);
    }

    return 0;
}