//Falcon-180B DATASET v1.0 Category: Building a FTP Client ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pthread.h>
#include <curl/curl.h>

#define BUFFER_SIZE 1024

typedef struct {
    char *url;
    FILE *fp;
    CURL *curl;
} download_data_t;

size_t write_data(void *ptr, size_t size, size_t nmemb, FILE *stream) {
    return fwrite(ptr, size, nmemb, stream);
}

void *download_file(void *arg) {
    download_data_t *data = (download_data_t *) arg;

    CURLcode res;
    curl_global_init(CURL_GLOBAL_DEFAULT);
    data->curl = curl_easy_init();

    if(data->curl) {
        curl_easy_setopt(data->curl, CURLOPT_URL, data->url);
        curl_easy_setopt(data->curl, CURLOPT_WRITEFUNCTION, write_data);
        curl_easy_setopt(data->curl, CURLOPT_WRITEDATA, data->fp);

        res = curl_easy_perform(data->curl);
        if(res!= CURLE_OK) {
            fprintf(stderr, "curl_easy_perform() failed: %s\n",
                    curl_easy_strerror(res));
        }

        curl_easy_cleanup(data->curl);
        data->curl = NULL;
    }

    return NULL;
}

int main() {
    pthread_t threads[10];
    download_data_t data[10];

    int i;
    for(i = 0; i < 10; i++) {
        data[i].url = "ftp://example.com/file" + i;
        data[i].fp = fopen("file" + i, "wb");
    }

    int rc;
    for(i = 0; i < 10; i++) {
        rc = pthread_create(&threads[i], NULL, download_file, (void *)&data[i]);
        if(rc) {
            fprintf(stderr, "Error: unable to create thread, %d\n", rc);
            exit(-1);
        }
    }

    for(i = 0; i < 10; i++) {
        pthread_join(threads[i], NULL);
    }

    curl_global_cleanup();

    return 0;
}