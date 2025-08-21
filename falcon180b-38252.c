//Falcon-180B DATASET v1.0 Category: Website Uptime Monitor ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <curl/curl.h>
#include <time.h>
#include <unistd.h>

#define WEBSITE_URL "https://example.com"
#define CHECK_INTERVAL 60

size_t WriteCallback(void* contents, size_t size, size_t nmemb, void* userp)
{
    ((char*)userp)[nmemb * size - 1] = '\0';
    return size * nmemb;
}

void CheckWebsiteUptime()
{
    CURL* curl;
    CURLcode res;
    char* response = NULL;

    curl_global_init(CURL_GLOBAL_DEFAULT);
    curl = curl_easy_init();

    if (curl)
    {
        curl_easy_setopt(curl, CURLOPT_URL, WEBSITE_URL);
        curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, WriteCallback);
        curl_easy_setopt(curl, CURLOPT_WRITEDATA, &response);

        res = curl_easy_perform(curl);

        if (res == CURLE_OK)
        {
            printf("Website is up and running!\n");
        }
        else
        {
            printf("Website is down. Error: %s\n", curl_easy_strerror(res));
        }

        curl_easy_cleanup(curl);
        curl_global_cleanup();
    }
}

int main()
{
    while (1)
    {
        CheckWebsiteUptime();
        sleep(CHECK_INTERVAL);
    }

    return 0;
}