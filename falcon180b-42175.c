//Falcon-180B DATASET v1.0 Category: Building a HTTP Client ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <curl/curl.h>

#define MAX_URL_LEN 1000
#define MAX_HEADER_LEN 1000

static size_t WriteCallback(void *contents, size_t size, size_t nmemb, void *userp)
{
    size_t realsize = size * nmemb;
    char *data = (char*)malloc(realsize + 1);
    if(data == NULL)
    {
        printf("Failed to allocate memory.\n");
        return 0;
    }

    memcpy(data, contents, realsize);
    data[realsize] = '\0';

    printf("%s", data);

    free(data);

    return realsize;
}

int main(int argc, char *argv[])
{
    CURL *curl;
    CURLcode res;

    if(argc!= 2)
    {
        printf("Usage: %s <URL>\n", argv[0]);
        return 1;
    }

    curl_global_init(CURL_GLOBAL_DEFAULT);

    curl = curl_easy_init();
    if(curl == NULL)
    {
        printf("Failed to initialize curl.\n");
        return 1;
    }

    curl_easy_setopt(curl, CURLOPT_URL, argv[1]);
    curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, WriteCallback);

    res = curl_easy_perform(curl);
    if(res!= CURLE_OK)
    {
        printf("Failed to perform request: %s\n", curl_easy_strerror(res));
        curl_easy_cleanup(curl);
        curl_global_cleanup();
        return 1;
    }

    curl_easy_cleanup(curl);
    curl_global_cleanup();

    return 0;
}