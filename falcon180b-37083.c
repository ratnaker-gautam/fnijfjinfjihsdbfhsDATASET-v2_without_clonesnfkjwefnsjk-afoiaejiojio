//Falcon-180B DATASET v1.0 Category: Building a HTTP Client ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <curl/curl.h>

#define MAX_URL_LEN 2048
#define MAX_RESPONSE_LEN 4096

static size_t WriteCallback(void* contents, size_t size, size_t nmemb, void* userp) {
    size_t realsize = size * nmemb;
    char* response = (char*)malloc(realsize + 1);
    memcpy(response, contents, realsize);
    response[realsize] = '\0';
    printf("%s", response);
    free(response);
    return realsize;
}

int main(int argc, char** argv) {
    if (argc!= 3) {
        printf("Usage: %s <HTTP method> <URL>\n", argv[0]);
        return 1;
    }

    CURL* curl;
    CURLcode res;

    curl_global_init(CURL_GLOBAL_DEFAULT);
    curl = curl_easy_init();

    if (curl) {
        char* method = argv[1];
        char* url = argv[2];
        char* http_version = "1.1";

        curl_easy_setopt(curl, CURLOPT_URL, url);
        curl_easy_setopt(curl, CURLOPT_CUSTOMREQUEST, method);
        curl_easy_setopt(curl, CURLOPT_HTTP_VERSION, http_version);
        curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, WriteCallback);

        res = curl_easy_perform(curl);

        if (res!= CURLE_OK) {
            printf("curl_easy_perform() failed: %s\n", curl_easy_strerror(res));
        } else {
            printf("curl_easy_perform() succeeded\n");
        }

        curl_easy_cleanup(curl);
        curl_global_cleanup();
    }

    return 0;
}