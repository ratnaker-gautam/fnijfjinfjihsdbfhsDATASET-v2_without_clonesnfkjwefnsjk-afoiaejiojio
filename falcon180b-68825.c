//Falcon-180B DATASET v1.0 Category: Building a FTP Client ; Style: configurable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <curl/curl.h>

static size_t WriteCallback(void *contents, size_t size, size_t nmemb, void *userp)
{
    size_t realsize = size * nmemb;
    FILE *fp = (FILE*)userp;
    return fwrite(contents, size, nmemb, fp);
}

int main(int argc, char *argv[])
{
    CURL *curl;
    FILE *fp;
    CURLcode res;

    if(argc < 3)
    {
        printf("Usage: %s <ftp_url> <output_file>\n", argv[0]);
        return 1;
    }

    curl_global_init(CURL_GLOBAL_DEFAULT);
    curl = curl_easy_init();

    if(curl)
    {
        fp = fopen(argv[2], "wb");
        if(!fp)
        {
            printf("Failed to open output file.\n");
            return 1;
        }

        curl_easy_setopt(curl, CURLOPT_URL, argv[1]);
        curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, WriteCallback);
        curl_easy_setopt(curl, CURLOPT_WRITEDATA, fp);

        res = curl_easy_perform(curl);
        if(res!= CURLE_OK)
        {
            printf("FTP transfer failed: %s\n", curl_easy_strerror(res));
        }
        else
        {
            printf("FTP transfer successful.\n");
        }

        fclose(fp);
        curl_easy_cleanup(curl);
    }

    curl_global_cleanup();
    return 0;
}