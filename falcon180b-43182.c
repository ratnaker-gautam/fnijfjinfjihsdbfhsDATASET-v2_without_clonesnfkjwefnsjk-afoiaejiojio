//Falcon-180B DATASET v1.0 Category: Building a HTTP Client ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <curl/curl.h>
#include <pthread.h>

#define NUM_THREADS 5

typedef struct {
    CURL *curl;
    char url[100];
} thread_data_t;

size_t WriteCallback(void *contents, size_t size, size_t nmemb, void *userp) {
    return size * nmemb;
}

void *fetch_url(void *arg) {
    thread_data_t *data = arg;

    CURLcode res;
    CURL *curl;

    curl_global_init(CURL_GLOBAL_DEFAULT);
    curl = curl_easy_init();

    if(curl) {
        curl_easy_setopt(curl, CURLOPT_URL, data->url);
        curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, WriteCallback);
        res = curl_easy_perform(curl);

        if(res!= CURLE_OK) {
            fprintf(stderr, "curl_easy_perform() failed: %s\n",
                    curl_easy_strerror(res));
        } else {
            printf("Thread %d completed successfully\n", pthread_self());
        }

        curl_easy_cleanup(curl);
    }

    return NULL;
}

int main(int argc, char *argv[]) {
    pthread_t threads[NUM_THREADS];
    thread_data_t data[NUM_THREADS];

    int i;
    for(i=0; i<NUM_THREADS; i++) {
        sprintf(data[i].url, "http://www.example.com/page%d", i+1);
        pthread_create(&threads[i], NULL, fetch_url, &data[i]);
    }

    for(i=0; i<NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    curl_global_cleanup();

    return 0;
}