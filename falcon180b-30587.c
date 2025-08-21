//Falcon-180B DATASET v1.0 Category: Browser Plugin ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <curl/curl.h>
#include <pthread.h>

size_t WriteCallback(void* contents, size_t size, size_t nmemb, void* userp)
{
    size_t realsize = size * nmemb;
    FILE* file = (FILE*)userp;
    return fwrite(contents, realsize, 1, file);
}

void* DownloadThread(void* arg)
{
    CURL* curl;
    CURLcode res;
    FILE* file;
    char url[100];

    strcpy(url, (char*)arg);

    curl_global_init(CURL_GLOBAL_DEFAULT);
    curl = curl_easy_init();

    if(curl) {
        file = fopen("download.html", "wb");
        curl_easy_setopt(curl, CURLOPT_URL, url);
        curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, WriteCallback);
        curl_easy_setopt(curl, CURLOPT_WRITEDATA, file);

        res = curl_easy_perform(curl);

        if(res!= CURLE_OK)
            fprintf(stderr, "curl_easy_perform() failed: %s\n",
                    curl_easy_strerror(res));

        curl_easy_cleanup(curl);
        fclose(file);
    }

    return NULL;
}

int main()
{
    pthread_t thread_id;
    char url[] = "https://example.com";

    pthread_create(&thread_id, NULL, DownloadThread, (void*)url);
    pthread_join(thread_id, NULL);

    return 0;
}