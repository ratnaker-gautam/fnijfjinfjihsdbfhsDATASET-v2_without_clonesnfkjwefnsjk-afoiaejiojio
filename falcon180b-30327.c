//Falcon-180B DATASET v1.0 Category: Internet Speed Test Application ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <curl/curl.h>

#define BUFFER_SIZE 1024

size_t WriteCallback(void* contents, size_t size, size_t nmemb, void* userp)
{
    ((char*)userp)[size * nmemb - 1] = '\0';
    return size * nmemb;
}

int main()
{
    CURL* curl;
    CURLcode res;
    char server_name[50] = "http://speedtest.net";
    char url[100] = "";
    char* response = NULL;
    FILE* fp;
    char filename[20] = "speedtest.txt";
    double speed = 0;

    curl_global_init(CURL_GLOBAL_DEFAULT);

    curl = curl_easy_init();

    if(curl)
    {
        sprintf(url, "%s/download.php", server_name);

        curl_easy_setopt(curl, CURLOPT_URL, url);
        curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, WriteCallback);
        curl_easy_setopt(curl, CURLOPT_WRITEDATA, &response);

        res = curl_easy_perform(curl);

        if(res!= CURLE_OK)
        {
            fprintf(stderr, "curl_easy_perform() failed: %s\n",
                    curl_easy_strerror(res));
        }

        curl_easy_cleanup(curl);

        fp = fopen(filename, "w");

        if(fp == NULL)
        {
            printf("Error creating file %s\n", filename);
            exit(1);
        }

        fprintf(fp, "%.2f\n", speed);

        fclose(fp);
    }

    curl_global_cleanup();

    return 0;
}