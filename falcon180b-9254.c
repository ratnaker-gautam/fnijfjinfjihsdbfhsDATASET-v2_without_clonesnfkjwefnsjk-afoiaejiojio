//Falcon-180B DATASET v1.0 Category: Building a HTTP Client ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <curl/curl.h>

static size_t WriteCallback(void* contents, size_t size, size_t nmemb, void* userp)
{
    size_t realsize = size * nmemb;
    FILE* file = (FILE*)userp;
    return fwrite(contents, size, nmemb, file);
}

int main(int argc, char* argv[])
{
    if(argc!= 3)
    {
        printf("Usage: %s <http://url> <output file>\n", argv[0]);
        return 1;
    }

    CURL* curl;
    FILE* file;
    CURLcode res;

    curl_global_init(CURL_GLOBAL_DEFAULT);
    curl = curl_easy_init();

    if(curl)
    {
        file = fopen(argv[2], "wb");
        if(!file)
        {
            printf("Failed to open file '%s'\n", argv[2]);
            return 1;
        }

        curl_easy_setopt(curl, CURLOPT_URL, argv[1]);
        curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, WriteCallback);
        curl_easy_setopt(curl, CURLOPT_WRITEDATA, file);

        res = curl_easy_perform(curl);

        if(res!= CURLE_OK)
        {
            printf("Failed to download '%s': %s\n", argv[1], curl_easy_strerror(res));
        }
        else
        {
            printf("Downloaded '%s' to '%s'\n", argv[1], argv[2]);
        }

        curl_easy_cleanup(curl);
        fclose(file);
    }

    curl_global_cleanup();
    return 0;
}