//Falcon-180B DATASET v1.0 Category: Building a FTP Client ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <curl/curl.h>

size_t WriteCallback(void *contents, size_t size, size_t nmemb, void *userp)
{
    size_t realsize = size * nmemb;
    FILE *file = (FILE *)userp;
    return fwrite(contents, realsize, 1, file);
}

int progress_callback(void *clientp, curl_off_t dltotal, curl_off_t dlnow, curl_off_t ultotal, curl_off_t ulnow)
{
    int id = *(int *)clientp;
    printf("Thread %d: Download progress: %ld of %ld bytes (%ld%%)\n", id, dlnow, dltotal, (dlnow * 100) / dltotal);
    return 0;
}

void *thread_download(void *param)
{
    CURL *curl;
    FILE *fp;
    CURLcode res;
    int id = *(int *)param;

    curl_global_init(CURL_GLOBAL_DEFAULT);
    curl = curl_easy_init();

    if(curl) {
        char url[100];
        sprintf(url, "ftp://ftp.gnu.org/gnu/README.txt");

        fp = fopen("README.txt", "wb");
        curl_easy_setopt(curl, CURLOPT_URL, url);
        curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, WriteCallback);
        curl_easy_setopt(curl, CURLOPT_WRITEDATA, fp);
        curl_easy_setopt(curl, CURLOPT_NOPROGRESS, 0L);
        curl_easy_setopt(curl, CURLOPT_PROGRESSFUNCTION, progress_callback);
        curl_easy_setopt(curl, CURLOPT_PROGRESSDATA, &id);

        res = curl_easy_perform(curl);

        if(res!= CURLE_OK) {
            fprintf(stderr, "Thread %d: Download failed: %s\n", id, curl_easy_strerror(res));
        } else {
            fprintf(stderr, "Thread %d: Download completed\n", id);
        }

        curl_easy_cleanup(curl);
        fclose(fp);
    }

    curl_global_cleanup();
    return NULL;
}

int main()
{
    pthread_t threads[5];
    int i;

    for(i = 0; i < 5; i++) {
        pthread_create(&threads[i], NULL, thread_download, (void *)&i);
    }

    for(i = 0; i < 5; i++) {
        pthread_join(threads[i], NULL);
    }

    return 0;
}