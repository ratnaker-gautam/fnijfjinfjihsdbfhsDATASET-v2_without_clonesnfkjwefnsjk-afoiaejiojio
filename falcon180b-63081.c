//Falcon-180B DATASET v1.0 Category: Building a HTTP Client ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pthread.h>
#include <curl/curl.h>

#define MAX_THREADS 10
#define MAX_URL_LEN 1000
#define MAX_DATA_LEN 100000

struct thread_data {
    char url[MAX_URL_LEN];
    char data[MAX_DATA_LEN];
    int index;
};

size_t WriteCallback(void *contents, size_t size, size_t nmemb, void *userp) {
    ((char*)userp)[strlen((char*)userp)] = '\0';
    return size * nmemb;
}

void *worker(void *arg) {
    struct thread_data *data = (struct thread_data*) arg;
    CURL *curl;
    CURLcode res;

    curl_global_init(CURL_GLOBAL_DEFAULT);
    curl = curl_easy_init();

    if(curl) {
        curl_easy_setopt(curl, CURLOPT_URL, data->url);
        curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, WriteCallback);
        curl_easy_setopt(curl, CURLOPT_WRITEDATA, data->data);
        curl_easy_perform(curl);
        curl_easy_cleanup(curl);
        printf("Thread %d completed request to %s\n", data->index, data->url);
    } else {
        printf("Thread %d failed to initialize curl\n", data->index);
    }

    curl_global_cleanup();
    return NULL;
}

int main() {
    pthread_t threads[MAX_THREADS];
    struct thread_data data[MAX_THREADS];
    int i, j;

    for(i = 0; i < MAX_THREADS; i++) {
        strcpy(data[i].url, "http://www.example.com");
        sprintf(data[i].data, "Thread %d response\n", i);
    }

    for(i = 0; i < MAX_THREADS; i++) {
        pthread_create(&threads[i], NULL, worker, (void*)&data[i]);
    }

    for(i = 0; i < MAX_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    return 0;
}