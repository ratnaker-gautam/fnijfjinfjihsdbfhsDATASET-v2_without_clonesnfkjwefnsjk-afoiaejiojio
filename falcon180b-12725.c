//Falcon-180B DATASET v1.0 Category: Website Uptime Monitor ; Style: lively
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <curl/curl.h>
#include <time.h>

#define SERVER_URL "http://www.example.com"
#define CHECK_INTERVAL 60 // in seconds

size_t WriteCallback(void* contents, size_t size, size_t nmemb, void* userp) {
    return size * nmemb;
}

int CheckServerStatus(char* response) {
    if (strstr(response, "200 OK")) {
        return 1;
    } else {
        return 0;
    }
}

void SendGetRequest(char* url) {
    CURL* curl;
    CURLcode res;
    curl_global_init(CURL_GLOBAL_DEFAULT);
    curl = curl_easy_init();

    if (curl) {
        curl_easy_setopt(curl, CURLOPT_URL, url);
        curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, WriteCallback);
        curl_easy_setopt(curl, CURLOPT_WRITEDATA, NULL);
        res = curl_easy_perform(curl);

        if (res!= CURLE_OK) {
            fprintf(stderr, "curl_easy_perform() failed: %s\n",
                    curl_easy_strerror(res));
        }

        curl_easy_cleanup(curl);
    }
}

int main() {
    char response[1024];
    while (1) {
        SendGetRequest(SERVER_URL);
        if (CheckServerStatus(response)) {
            printf("Server is up and running!\n");
        } else {
            printf("Server is down!\n");
        }

        sleep(CHECK_INTERVAL);
    }

    return 0;
}