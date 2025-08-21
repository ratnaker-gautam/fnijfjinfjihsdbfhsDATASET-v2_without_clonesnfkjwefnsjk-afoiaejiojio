//Falcon-180B DATASET v1.0 Category: Building a HTTP Client ; Style: energetic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <curl/curl.h>

size_t WriteCallback(void* contents, size_t size, size_t nmemb, void* userp)
{
    size_t realsize = size * nmemb;
    printf("%s", (char*)contents);
    return realsize;
}

int main()
{
    CURL* curl;
    CURLcode res;
    curl_global_init(CURL_GLOBAL_DEFAULT);
    curl = curl_easy_init();

    if(curl)
    {
        char* url = "https://www.example.com";
        res = curl_easy_setopt(curl, CURLOPT_URL, url);
        if(res!= CURLE_OK)
        {
            printf("Error: %s\n", curl_easy_strerror(res));
            curl_easy_cleanup(curl);
            curl_global_cleanup();
            return 1;
        }

        res = curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, WriteCallback);
        if(res!= CURLE_OK)
        {
            printf("Error: %s\n", curl_easy_strerror(res));
            curl_easy_cleanup(curl);
            curl_global_cleanup();
            return 1;
        }

        res = curl_easy_perform(curl);
        if(res!= CURLE_OK)
        {
            printf("Error: %s\n", curl_easy_strerror(res));
            curl_easy_cleanup(curl);
            curl_global_cleanup();
            return 1;
        }

        curl_easy_cleanup(curl);
        curl_global_cleanup();
    }

    return 0;
}