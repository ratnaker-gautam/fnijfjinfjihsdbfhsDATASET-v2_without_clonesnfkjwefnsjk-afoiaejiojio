//Falcon-180B DATASET v1.0 Category: Internet Speed Test Application ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <curl/curl.h>
#include <math.h>

#define SERVER_URL "http://speedtest.net/speedtest.php"

typedef struct {
    char *url;
    long response_code;
    double download_speed;
    double upload_speed;
} speed_test_result;

size_t WriteCallback(void *contents, size_t size, size_t nmemb, void *userp) {
    speed_test_result *result = (speed_test_result *)userp;
    size_t realsize = size * nmemb;
    result->response_code = atoi(contents);
    return realsize;
}

size_t ReadCallback(void *ptr, size_t size, size_t nmemb, void *userp) {
    size_t realsize = fwrite(ptr, size, nmemb, stdout);
    return realsize;
}

int main() {
    CURL *curl;
    CURLcode res;
    speed_test_result result;

    curl_global_init(CURL_GLOBAL_DEFAULT);
    curl = curl_easy_init();

    if(curl) {
        curl_easy_setopt(curl, CURLOPT_URL, SERVER_URL);
        curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, WriteCallback);
        curl_easy_setopt(curl, CURLOPT_WRITEDATA, &result);
        curl_easy_setopt(curl, CURLOPT_READFUNCTION, ReadCallback);
        res = curl_easy_perform(curl);

        if(res!= CURLE_OK) {
            fprintf(stderr, "curl_easy_perform() failed: %s\n",
                    curl_easy_strerror(res));
        }

        curl_easy_cleanup(curl);
    }

    if(result.response_code == 200) {
        printf("Download Speed: %.2f kbps\n", result.download_speed / 1024);
        printf("Upload Speed: %.2f kbps\n", result.upload_speed / 1024);
    } else {
        printf("Error: Unable to perform speed test\n");
    }

    curl_global_cleanup();
    return 0;
}