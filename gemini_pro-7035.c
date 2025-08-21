//GEMINI-pro DATASET v1.0 Category: Website Uptime Monitor ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <curl/curl.h>
#include <pthread.h>
#include <signal.h>

#define URL "http://example.com/"
#define INTERVAL 60 // in seconds
#define MAX_FAILURES 3

int failures = 0;
int running = 1;

void sigint_handler(int sig) {
    running = 0;
}

void *monitor_thread(void *args) {
    while (running) {
        CURL *curl;
        CURLcode res;

        curl = curl_easy_init();
        if (!curl) {
            fprintf(stderr, "curl_easy_init() failed\n");
            exit(EXIT_FAILURE);
        }

        curl_easy_setopt(curl, CURLOPT_URL, URL);
        curl_easy_setopt(curl, CURLOPT_TIMEOUT, 10);
        curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, NULL);

        res = curl_easy_perform(curl);
        if (res != CURLE_OK) {
            fprintf(stderr, "curl_easy_perform() failed: %s\n", curl_easy_strerror(res));
            failures++;
            if (failures >= MAX_FAILURES) {
                running = 0;
            }
        } else {
            failures = 0;
        }

        curl_easy_cleanup(curl);
        sleep(INTERVAL);
    }

    return NULL;
}

int main(int argc, char *argv[]) {
    pthread_t tid;
    int ret;

    signal(SIGINT, sigint_handler);

    ret = pthread_create(&tid, NULL, monitor_thread, NULL);
    if (ret) {
        fprintf(stderr, "pthread_create() failed\n");
        exit(EXIT_FAILURE);
    }

    while (running) {
        sleep(1);
    }

    pthread_join(tid, NULL);

    return EXIT_SUCCESS;
}