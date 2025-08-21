//GEMINI-pro DATASET v1.0 Category: Internet Speed Test Application ; Style: imaginative
// Embark upon a whimsical journey into the realm of internet speed, intrepid traveler!

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/time.h>
#include <curl/curl.h>

typedef struct {
    double size;
    double start;
    double end;
} SpeedTestResult;

size_t write_to_memory(void *ptr, size_t size, size_t nmemb, void *userdata) {
    SpeedTestResult *result = (SpeedTestResult*) userdata;
    size_t realsize = size * nmemb;
    result->size += realsize;
    return realsize;
}

void print_test_result(const char* url, SpeedTestResult result) {
    printf("Testing download speed from %s\n", url);
    printf("Size: %.2lf MB\n", result.size / (1024 * 1024));
    printf("Start time: %.4lf\n", result.start);
    printf("End time: %.4lf\n", result.end);
    printf("Elapsed time: %.4lf seconds\n", result.end - result.start);
    printf("Speed: %.2lf MB/s\n", result.size / ((result.end - result.start) * (1024 * 1024)));
    puts("");
}

int main(int argc, char* argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <URL>\n", argv[0]);
        return 1;
    }
    char *url = argv[1];

    CURL *curl = curl_easy_init();
    if (!curl) {
        fprintf(stderr, "Failed to initialize libcurl\n");
        return 1;
    }

    SpeedTestResult result = {0, 0, 0};
    curl_easy_setopt(curl, CURLOPT_URL, url);
    curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, write_to_memory);
    curl_easy_setopt(curl, CURLOPT_WRITEDATA, &result);
    
    struct timeval start, end;
    gettimeofday(&start, NULL);
    curl_easy_perform(curl);
    gettimeofday(&end, NULL);

    result.end = end.tv_sec + end.tv_usec / 1000000.0;
    result.start = start.tv_sec + start.tv_usec / 1000000.0;

    curl_easy_cleanup(curl);
    print_test_result(url, result);
    return 0;
}