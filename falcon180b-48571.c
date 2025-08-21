//Falcon-180B DATASET v1.0 Category: Building a HTTP Client ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <curl/curl.h>

size_t WriteCallback(void* contents, size_t size, size_t nmemb, void* userp)
{
    size_t realsize = size * nmemb;
    FILE* file = (FILE*)userp;
    return fwrite(contents, size, nmemb, file);
}

int main(int argc, char* argv[])
{
    if(argc!= 3)
    {
        printf("Usage: %s <HTTP method> <URL>\n", argv[0]);
        return 1;
    }

    CURL* curl = curl_easy_init();
    if(curl == NULL)
    {
        printf("Error: Failed to initialize curl\n");
        return 1;
    }

    curl_easy_setopt(curl, CURLOPT_URL, argv[2]);
    curl_easy_setopt(curl, CURLOPT_CUSTOMREQUEST, argv[1]);

    FILE* file = fopen("response.txt", "wb");
    if(file == NULL)
    {
        printf("Error: Failed to open response file\n");
        curl_easy_cleanup(curl);
        return 1;
    }

    curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, WriteCallback);
    curl_easy_setopt(curl, CURLOPT_WRITEDATA, file);

    CURLcode res = curl_easy_perform(curl);
    if(res!= CURLE_OK)
    {
        printf("Error: %s\n", curl_easy_strerror(res));
        fclose(file);
        curl_easy_cleanup(curl);
        return 1;
    }

    fclose(file);
    curl_easy_cleanup(curl);

    printf("Request sent successfully\n");
    return 0;
}