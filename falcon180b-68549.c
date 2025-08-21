//Falcon-180B DATASET v1.0 Category: Website Uptime Monitor ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <curl/curl.h>
#include <time.h>

#define WEBSITE "http://www.google.com"
#define TIMEOUT 10

size_t WriteCallback(void* contents, size_t size, size_t nmemb, void* userp)
{
    size_t realsize = size * nmemb;
    FILE* file = (FILE*)userp;
    return fwrite(contents, realsize, 1, file);
}

int main()
{
    CURL* curl;
    FILE* file;
    CURLcode res;

    curl_global_init(CURL_GLOBAL_DEFAULT);
    curl = curl_easy_init();

    if(curl)
    {
        file = fopen("website.html", "wb");
        if(file)
        {
            curl_easy_setopt(curl, CURLOPT_URL, WEBSITE);
            curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, WriteCallback);
            curl_easy_setopt(curl, CURLOPT_WRITEDATA, file);
            curl_easy_setopt(curl, CURLOPT_TIMEOUT, TIMEOUT);

            res = curl_easy_perform(curl);

            if(res == CURLE_OK)
            {
                printf("Website is up and running!\n");
            }
            else
            {
                printf("Website is down!\n");
            }

            fclose(file);
            curl_easy_cleanup(curl);
        }
        else
        {
            printf("Failed to open file.\n");
        }
    }
    else
    {
        printf("Failed to initialize curl.\n");
    }

    curl_global_cleanup();
    return 0;
}