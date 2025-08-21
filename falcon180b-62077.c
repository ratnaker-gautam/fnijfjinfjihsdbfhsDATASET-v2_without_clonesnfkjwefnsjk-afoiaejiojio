//Falcon-180B DATASET v1.0 Category: Website Uptime Monitor ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <curl/curl.h>
#include <sys/timeb.h>

#define SERVER_URL "https://www.example.com"
#define CHECK_INTERVAL 60 // seconds
#define MAX_FAILURES 3

struct timeb last_check;
int failures = 0;

size_t WriteCallback(void* contents, size_t size, size_t nmemb, void* userp)
{
    return size * nmemb;
}

int main()
{
    CURL* curl;
    CURLcode res;

    curl_global_init(CURL_GLOBAL_DEFAULT);
    curl = curl_easy_init();

    if (curl) {
        curl_easy_setopt(curl, CURLOPT_URL, SERVER_URL);
        curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, WriteCallback);
        curl_easy_setopt(curl, CURLOPT_WRITEDATA, NULL);

        while (1) {
            res = curl_easy_perform(curl);

            if (res!= CURLE_OK) {
                printf("Curl error: %s\n", curl_easy_strerror(res));
                failures++;
            } else {
                failures = 0;
            }

            if (failures >= MAX_FAILURES) {
                printf("Website is down!\n");
            }

            gettimeofday(&last_check, NULL);

            sleep(CHECK_INTERVAL);
        }

        curl_easy_cleanup(curl);
    }

    curl_global_cleanup();
    return 0;
}