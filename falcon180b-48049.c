//Falcon-180B DATASET v1.0 Category: Website Uptime Monitor ; Style: Ada Lovelace
#include <stdio.h>
#include <stdlib.h>
#include <curl/curl.h>
#include <string.h>
#include <errno.h>
#include <time.h>
#include <sys/time.h>
#include <pthread.h>

#define MAX_URL_LEN 1024
#define MAX_THREADS 10
#define SLEEP_TIME 5 // In seconds

typedef struct {
    char *url;
    int thread_id;
} ThreadData;

void *monitor_thread(void *data) {
    ThreadData *thread_data = (ThreadData *) data;
    CURL *curl;
    CURLcode res;
    time_t now;

    curl_global_init(CURL_GLOBAL_DEFAULT);
    curl = curl_easy_init();

    if(curl) {
        curl_easy_setopt(curl, CURLOPT_URL, thread_data->url);
        res = curl_easy_perform(curl);

        if(res!= CURLE_OK) {
            fprintf(stderr, "Thread %d: curl_easy_perform() failed: %s\n", thread_data->thread_id, curl_easy_strerror(res));
        } else {
            now = time(NULL);
            printf("Thread %d: %s is up at %s\n", thread_data->thread_id, thread_data->url, ctime(&now));
        }

        curl_easy_cleanup(curl);
    } else {
        fprintf(stderr, "Thread %d: curl_easy_init() failed\n", thread_data->thread_id);
    }

    pthread_exit(NULL);
}

int main() {
    FILE *fp;
    char line[MAX_URL_LEN];
    ThreadData threads[MAX_THREADS];
    pthread_t thread_id[MAX_THREADS];
    int num_threads = 0;

    fp = fopen("urls.txt", "r");

    if(fp == NULL) {
        fprintf(stderr, "Error: Unable to open urls.txt\n");
        exit(1);
    }

    while(fgets(line, MAX_URL_LEN, fp)!= NULL) {
        if(num_threads >= MAX_THREADS) {
            fprintf(stderr, "Error: Maximum number of threads reached\n");
            exit(1);
        }

        threads[num_threads].url = strdup(line);
        threads[num_threads].thread_id = num_threads + 1; // Thread IDs start from 1
        num_threads++;
    }

    fclose(fp);

    for(int i = 0; i < num_threads; i++) {
        pthread_create(&thread_id[i], NULL, monitor_thread, &threads[i]);
    }

    for(int i = 0; i < num_threads; i++) {
        pthread_join(thread_id[i], NULL);
    }

    return 0;
}