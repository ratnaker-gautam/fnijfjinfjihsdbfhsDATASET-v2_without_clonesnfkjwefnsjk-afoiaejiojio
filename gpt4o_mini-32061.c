//GPT-4o-mini DATASET v1.0 Category: Browser Plugin ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <pthread.h>
#include <curl/curl.h>
#include <json-c/json.h>

#define URL_SIZE 1024
#define MAX_URLS 100
#define BUFFER_SIZE 1024

typedef struct {
    char urls[MAX_URLS][URL_SIZE];
    int count;
    pthread_mutex_t lock;
} UrlList;

typedef struct {
    UrlList *urlList;
    int thread_id;
} ThreadData;

size_t write_callback(void *ptr, size_t size, size_t nmemb, void *userdata) {
    size_t real_size = size * nmemb;
    char *buffer = (char *) malloc(real_size + 1);
    
    if (buffer == NULL) {
        fprintf(stderr, "Unable to allocate memory.\n");
        return 0;
    }
    
    memcpy(buffer, ptr, real_size);
    buffer[real_size] = '\0';
    
    printf("Thread %d received data: %s\n", *(int *)userdata, buffer);
    free(buffer);
    
    return real_size;
}

void *fetch_url(void *thread_data) {
    ThreadData *data = (ThreadData *) thread_data;
    UrlList *urlList = data->urlList;

    for (int i = 0; i < urlList->count; i++) {
        pthread_mutex_lock(&urlList->lock);
        const char *url = urlList->urls[i];
        pthread_mutex_unlock(&urlList->lock);
        
        CURL *curl;
        CURLcode res;
        int id = data->thread_id;

        curl = curl_easy_init();
        if (curl) {
            curl_easy_setopt(curl, CURLOPT_URL, url);
            curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, write_callback);
            curl_easy_setopt(curl, CURLOPT_WRITEDATA, &id);
            res = curl_easy_perform(curl);
            
            if (res != CURLE_OK) {
                fprintf(stderr, "Thread %d failed: %s\n", id, curl_easy_strerror(res));
            }

            curl_easy_cleanup(curl);
        }
    }

    return NULL;
}

int main(int argc, char **argv) {
    if (argc < 2) {
        fprintf(stderr, "Usage: %s <url1> <url2> ... <urlN>\n", argv[0]);
        return 1;
    }

    UrlList urlList;
    urlList.count = argc - 1;
    pthread_mutex_init(&urlList.lock, NULL);
    
    for (int i = 0; i < urlList.count; i++) {
        strncpy(urlList.urls[i], argv[i + 1], URL_SIZE - 1);
        urlList.urls[i][URL_SIZE - 1] = '\0'; // Ensure null termination
    }

    const int num_threads = 4;
    pthread_t threads[num_threads];
    ThreadData thread_data[num_threads];

    for (int i = 0; i < num_threads; i++) {
        thread_data[i].urlList = &urlList;
        thread_data[i].thread_id = i;
        if (pthread_create(&threads[i], NULL, fetch_url, (void *) &thread_data[i]) != 0) {
            fprintf(stderr, "Failed to create thread %d\n", i);
            return 1; // Exit on thread creation failure
        }
    }

    for (int i = 0; i < num_threads; i++) {
        pthread_join(threads[i], NULL);
    }

    pthread_mutex_destroy(&urlList.lock);
    return 0;
}