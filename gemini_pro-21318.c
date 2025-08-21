//GEMINI-pro DATASET v1.0 Category: Internet Speed Test Application ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/time.h>
#include <unistd.h>
#include <curl/curl.h>

#define URL "http://speedtest.net"
#define TIMEOUT 10
#define NUM_TESTS 10

typedef struct {
    size_t size;
    double time;
} result_t;

size_t write_data(void *ptr, size_t size, size_t nmemb, void *stream) {
    result_t *result = (result_t *)stream;
    result->size += size * nmemb;
    return size * nmemb;
}

double get_time() {
    struct timeval tv;
    gettimeofday(&tv, NULL);
    return tv.tv_sec + tv.tv_usec / 1e6;
}

int main() {
    if (curl_global_init(CURL_GLOBAL_ALL) != CURLE_OK) {
        fprintf(stderr, "Error initializing curl\n");
        return EXIT_FAILURE;
    }

    CURL *curl = curl_easy_init();
    if (!curl) {
        fprintf(stderr, "Error initializing curl handle\n");
        curl_global_cleanup();
        return EXIT_FAILURE;
    }

    curl_easy_setopt(curl, CURLOPT_URL, URL);
    curl_easy_setopt(curl, CURLOPT_TIMEOUT, TIMEOUT);
    curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, write_data);

    result_t results[NUM_TESTS];
    for (int i = 0; i < NUM_TESTS; i++) {
        results[i].size = 0;
        results[i].time = get_time();
        if (curl_easy_perform(curl) != CURLE_OK) {
            fprintf(stderr, "Error performing curl request\n");
            results[i].size = -1;
        }
        results[i].time = get_time() - results[i].time;
    }

    curl_easy_cleanup(curl);
    curl_global_cleanup();

    double avg_speed = 0;
    for (int i = 0; i < NUM_TESTS; i++) {
        if (results[i].size > 0) {
            avg_speed += results[i].size / results[i].time;
        }
    }

    avg_speed /= NUM_TESTS;

    printf("Average speed: %.2f MB/s\n", avg_speed / 1e6);

    return EXIT_SUCCESS;
}