//Falcon-180B DATASET v1.0 Category: Website Uptime Monitor ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <curl/curl.h>
#include <string.h>
#include <time.h>

static size_t WriteCallback(void *contents, size_t size, size_t nmemb, void *userp)
{
    return size * nmemb;
}

void check_website(char* domain)
{
    CURL *curl;
    CURLcode res;
    char readBuffer[1024];
    time_t start_time, end_time;
    double time_elapsed;

    curl_global_init(CURL_GLOBAL_DEFAULT);
    curl = curl_easy_init();

    if(curl) {
        curl_easy_setopt(curl, CURLOPT_URL, domain);
        curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, WriteCallback);
        curl_easy_setopt(curl, CURLOPT_WRITEDATA, &readBuffer);
        res = curl_easy_perform(curl);

        if(res!= CURLE_OK)
            fprintf(stderr, "curl_easy_perform() failed: %s\n",
                    curl_easy_strerror(res));

        start_time = time(NULL);
        while((res = curl_easy_getinfo(curl, CURLINFO_HTTP_CODE, NULL))!= CURLE_OK) {
            if(res == CURLE_AGAIN) {
                end_time = time(NULL);
                time_elapsed = difftime(end_time, start_time);
                if(time_elapsed >= 10) {
                    fprintf(stderr, "Timeout reached, exiting...\n");
                    exit(1);
                }
            }
        }
        end_time = time(NULL);
        time_elapsed = difftime(end_time, start_time);

        if(res == CURLE_OK) {
            if(readBuffer[0] == '2') {
                printf("Website %s is up and running.\n", domain);
            } else {
                printf("Website %s is down.\n", domain);
            }
        } else {
            printf("Failed to retrieve website status.\n");
        }

        curl_easy_cleanup(curl);
        curl_global_cleanup();
    } else {
        fprintf(stderr, "curl_easy_init() failed\n");
    }
}

int main(int argc, char* argv[])
{
    if(argc!= 2) {
        printf("Usage: %s <website_domain>\n", argv[0]);
        return 1;
    }

    check_website(argv[1]);
    return 0;
}