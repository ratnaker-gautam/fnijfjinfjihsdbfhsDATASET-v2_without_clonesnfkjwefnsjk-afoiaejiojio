//Falcon-180B DATASET v1.0 Category: Building a IMAP Client ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <curl/curl.h>

#define MAX_LINE_LENGTH 4096

static size_t WriteCallback(void *contents, size_t size, size_t nmemb, void *userp)
{
    size_t realsize = size * nmemb;
    char *buffer = (char *)contents;
    FILE *file = (FILE *)userp;

    if (fwrite(buffer, realsize, 1, file)!= 1)
    {
        return 0;
    }

    return realsize;
}

static int ProgressCallback(void *clientp, curl_off_t dltotal, curl_off_t dlnow, curl_off_t ultotal, curl_off_t ulnow)
{
    int id = *((int *)clientp);
    double progress = (double)((dltotal - dlnow) / dltotal) * 100.0;

    printf("Thread %d: Download progress: %.2f%%\n", id, progress);

    return 0;
}

void *DownloadThread(void *arg)
{
    char url[MAX_LINE_LENGTH];
    FILE *file;
    CURL *curl;
    CURLcode res;
    int id = *((int *)arg);

    sprintf(url, "https://example.com/mail/%d", id);

    curl_global_init(CURL_GLOBAL_DEFAULT);
    curl = curl_easy_init();

    if (curl)
    {
        file = fopen("mail.txt", "wb");
        curl_easy_setopt(curl, CURLOPT_URL, url);
        curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, WriteCallback);
        curl_easy_setopt(curl, CURLOPT_WRITEDATA, file);
        curl_easy_setopt(curl, CURLOPT_NOPROGRESS, 0L);
        curl_easy_setopt(curl, CURLOPT_PROGRESSFUNCTION, ProgressCallback);
        curl_easy_setopt(curl, CURLOPT_PROGRESSDATA, &id);

        res = curl_easy_perform(curl);

        if (res!= CURLE_OK)
        {
            fprintf(stderr, "Thread %d: Download failed: %s\n", id, curl_easy_strerror(res));
        }

        curl_easy_cleanup(curl);
        fclose(file);
    }

    return NULL;
}

int main()
{
    pthread_t threads[10];
    int i;

    for (i = 0; i < 10; i++)
    {
        pthread_create(&threads[i], NULL, DownloadThread, &i);
    }

    for (i = 0; i < 10; i++)
    {
        pthread_join(threads[i], NULL);
    }

    curl_global_cleanup();

    return 0;
}