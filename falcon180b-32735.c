//Falcon-180B DATASET v1.0 Category: Building a HTTP Client ; Style: genious
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <curl/curl.h>

#define BUFFER_SIZE 1024

static size_t WriteCallback(void* contents, size_t size, size_t nmemb, void* userp)
{
    size_t realsize = size * nmemb;
    char* buffer = (char*)malloc(realsize + 1);
    if (buffer == NULL)
    {
        fprintf(stderr, "Failed to allocate memory\n");
        return 0;
    }

    memcpy(buffer, contents, realsize);
    buffer[realsize] = '\0';

    printf("%s", buffer);

    free(buffer);
    return realsize;
}

int main()
{
    CURL* curl;
    CURLcode res;

    curl_global_init(CURL_GLOBAL_DEFAULT);

    curl = curl_easy_init();
    if (curl == NULL)
    {
        fprintf(stderr, "Failed to initialize curl\n");
        return 1;
    }

    res = curl_easy_setopt(curl, CURLOPT_URL, "http://example.com");
    if (res!= CURLE_OK)
    {
        fprintf(stderr, "Failed to set URL\n");
        curl_easy_cleanup(curl);
        return 1;
    }

    res = curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, WriteCallback);
    if (res!= CURLE_OK)
    {
        fprintf(stderr, "Failed to set write callback\n");
        curl_easy_cleanup(curl);
        return 1;
    }

    res = curl_easy_perform(curl);
    if (res!= CURLE_OK)
    {
        fprintf(stderr, "Failed to perform request\n");
        curl_easy_cleanup(curl);
        return 1;
    }

    curl_easy_cleanup(curl);
    curl_global_cleanup();

    return 0;
}