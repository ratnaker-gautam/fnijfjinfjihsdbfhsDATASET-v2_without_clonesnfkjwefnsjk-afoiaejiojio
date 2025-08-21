//Falcon-180B DATASET v1.0 Category: Internet Speed Test Application ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <curl/curl.h>

typedef struct {
    double download_speed;
    double upload_speed;
    double ping;
} speed_test_results;

size_t write_data(void* buffer, size_t size, size_t nmemb, void* userp) {
    speed_test_results* results = (speed_test_results*)userp;
    char* data = (char*)buffer;
    size_t len = size * nmemb;
    if (len > 0) {
        results->download_speed += len;
    }
    return len;
}

speed_test_results run_speed_test(const char* server_url) {
    speed_test_results results = {0};
    CURL* curl;
    CURLcode res;

    curl_global_init(CURL_GLOBAL_DEFAULT);
    curl = curl_easy_init();

    if (curl) {
        curl_easy_setopt(curl, CURLOPT_URL, server_url);
        curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, write_data);
        curl_easy_setopt(curl, CURLOPT_WRITEDATA, &results);

        res = curl_easy_perform(curl);
        if (res!= CURLE_OK) {
            fprintf(stderr, "curl_easy_perform() failed: %s\n",
                    curl_easy_strerror(res));
        }

        curl_easy_cleanup(curl);
    }

    curl_global_cleanup();

    return results;
}

void print_speed_test_results(const speed_test_results* results) {
    printf("download speed: %.2f mbps\n", results->download_speed / (1024 * 1024));
    printf("upload speed: %.2f mbps\n", results->download_speed / (1024 * 1024));
    printf("ping: %.2f ms\n", results->ping);
}

int main(int argc, char** argv) {
    if (argc!= 2) {
        fprintf(stderr, "usage: %s <server_url>\n", argv[0]);
        return 1;
    }

    const char* server_url = argv[1];
    speed_test_results results = run_speed_test(server_url);
    print_speed_test_results(&results);

    return 0;
}