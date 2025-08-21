//Falcon-180B DATASET v1.0 Category: Building a IMAP Client ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <curl/curl.h>

static size_t WriteCallback(void *contents, size_t size, size_t nmemb, void *userp)
{
    return size * nmemb;
}

static int ProgressCallback(void *clientp, curl_off_t dltotal, curl_off_t dlnow, curl_off_t ultotal, curl_off_t ulnow)
{
    int id = *((int*)clientp);
    printf("Thread %d: Download progress: %ld of %ld bytes\r", id, dlnow, dltotal);
    return 0;
}

void *DownloadThread(void *arg)
{
    CURL *curl;
    CURLcode res;
    char url[100];
    FILE *fp;
    int id = *((int*)arg);

    sprintf(url, "https://imap.gmail.com/fetch/?q=%d", id);

    curl_global_init(CURL_GLOBAL_DEFAULT);
    curl = curl_easy_init();

    if(curl) {
        fp = fopen("email.txt", "wb");
        curl_easy_setopt(curl, CURLOPT_URL, url);
        curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, WriteCallback);
        curl_easy_setopt(curl, CURLOPT_WRITEDATA, fp);
        curl_easy_setopt(curl, CURLOPT_NOPROGRESS, 0L);
        curl_easy_setopt(curl, CURLOPT_PROGRESSFUNCTION, ProgressCallback);
        curl_easy_setopt(curl, CURLOPT_PROGRESSDATA, &id);

        res = curl_easy_perform(curl);

        if(res!= CURLE_OK)
            fprintf(stderr, "Thread %d: Download failed: %s\n", id, curl_easy_strerror(res));

        curl_easy_cleanup(curl);
        fclose(fp);
    }

    return NULL;
}

int main()
{
    pthread_t threads[10];
    int ids[10] = {1, 2, 3, 4, 5, 6, 7, 8, 9, 10};

    for(int i=0; i<10; i++) {
        pthread_create(&threads[i], NULL, DownloadThread, &ids[i]);
    }

    for(int i=0; i<10; i++) {
        pthread_join(threads[i], NULL);
    }

    return 0;
}