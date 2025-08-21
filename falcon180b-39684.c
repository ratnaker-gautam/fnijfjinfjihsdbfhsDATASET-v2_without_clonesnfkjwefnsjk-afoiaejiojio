//Falcon-180B DATASET v1.0 Category: Website Uptime Monitor ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <curl/curl.h>
#include <time.h>
#include <pthread.h>

#define TRUE 1
#define FALSE 0
#define THREAD_COUNT 10
#define CHECK_INTERVAL 60 // seconds

// Struct to store website information
typedef struct {
    char *url;
    char *name;
} website_t;

// Function to perform HTTP GET request and return response code
int http_get(char *url) {
    CURL *curl;
    CURLcode res;

    curl_global_init(CURL_GLOBAL_DEFAULT);
    curl = curl_easy_init();

    if(curl) {
        curl_easy_setopt(curl, CURLOPT_URL, url);
        curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, NULL);
        curl_easy_setopt(curl, CURLOPT_WRITEDATA, NULL);
        res = curl_easy_perform(curl);
        if(res!= CURLE_OK)
            fprintf(stderr, "curl_easy_perform() failed: %s\n",
                    curl_easy_strerror(res));

        curl_easy_cleanup(curl);
    }

    curl_global_cleanup();

    return res;
}

// Function to check if a website is up
void *check_website(void *param) {
    website_t *website = (website_t *) param;
    time_t current_time;
    struct tm *time_info;
    char buf[80];

    while(TRUE) {
        time(&current_time);
        time_info = localtime(&current_time);
        strftime(buf, 80, "%Y-%m-%d %H:%M:%S", time_info);

        if(http_get(website->url) == 200) {
            printf("%s - %s is UP\n", buf, website->name);
        } else {
            printf("%s - %s is DOWN\n", buf, website->name);
        }

        sleep(CHECK_INTERVAL);
    }

    return NULL;
}

// Main function
int main() {
    pthread_t threads[THREAD_COUNT];
    website_t websites[THREAD_COUNT] = {{"http://example.com", "Example Website"},
                                        {"http://google.com", "Google"},
                                        {"http://yahoo.com", "Yahoo"}};

    int i;
    for(i = 0; i < THREAD_COUNT; i++) {
        pthread_create(&threads[i], NULL, check_website, &websites[i]);
    }

    for(i = 0; i < THREAD_COUNT; i++) {
        pthread_join(threads[i], NULL);
    }

    return 0;
}