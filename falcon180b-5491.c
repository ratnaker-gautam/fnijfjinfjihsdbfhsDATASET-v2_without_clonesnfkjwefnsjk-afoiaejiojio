//Falcon-180B DATASET v1.0 Category: Building a HTTP Client ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <curl/curl.h>
#include <pthread.h>
#include <semaphore.h>

#define MAX_THREADS 10
#define MAX_REQUESTS 100

// global variables
int thread_count = 0;
pthread_t threads[MAX_THREADS];
sem_t mutex;

// function prototypes
void *http_client(void *arg);
int init_semaphore();
void cleanup_semaphore();

// main function
int main() {
    int i;
    char *urls[MAX_REQUESTS] = {
        "http://www.example.com",
        "http://www.google.com",
        "http://www.yahoo.com",
        "http://www.facebook.com",
        "http://www.twitter.com",
        "http://www.linkedin.com",
        "http://www.instagram.com",
        "http://www.youtube.com",
        "http://www.amazon.com",
        "http://www.wikipedia.org"
    };

    int rc = init_semaphore();
    if (rc!= 0) {
        printf("Error initializing semaphore\n");
        return 1;
    }

    for (i = 0; i < MAX_REQUESTS; i++) {
        pthread_create(&threads[i], NULL, http_client, &urls[i]);
    }

    for (i = 0; i < MAX_REQUESTS; i++) {
        pthread_join(threads[i], NULL);
    }

    cleanup_semaphore();
    return 0;
}

// thread function
void *http_client(void *arg) {
    char *url = arg;
    CURL *curl;
    CURLcode res;

    curl_global_init(CURL_GLOBAL_DEFAULT);
    curl = curl_easy_init();

    if (curl) {
        curl_easy_setopt(curl, CURLOPT_URL, url);
        res = curl_easy_perform(curl);
        if (res!= CURLE_OK)
            fprintf(stderr, "curl_easy_perform() failed: %s\n",
                    curl_easy_strerror(res));
        curl_easy_cleanup(curl);
    }

    return NULL;
}

// semaphore functions
int init_semaphore() {
    int rc;
    sem_init(&mutex, 0, 1);
    rc = pthread_mutex_init(&mutex, NULL);
    if (rc!= 0) {
        printf("Error initializing mutex\n");
        return -1;
    }
    return 0;
}

void cleanup_semaphore() {
    pthread_mutex_destroy(&mutex);
    sem_destroy(&mutex);
}