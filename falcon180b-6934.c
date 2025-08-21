//Falcon-180B DATASET v1.0 Category: Building a HTTP Client ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <curl/curl.h>
#include <pthread.h>

size_t WriteCallback(void *contents, size_t size, size_t nmemb, void *userp) {
    return size * nmemb;
}

void *thread_func(void *arg) {
    CURL *curl;
    CURLcode res;
    char url[100];

    strcpy(url, (char *) arg);

    curl_global_init(CURL_GLOBAL_DEFAULT);
    curl = curl_easy_init();

    if(curl) {
        curl_easy_setopt(curl, CURLOPT_URL, url);
        curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, WriteCallback);
        res = curl_easy_perform(curl);

        if(res!= CURLE_OK)
            fprintf(stderr, "curl_easy_perform() failed: %s\n",
                    curl_easy_strerror(res));

        curl_easy_cleanup(curl);
    }

    return NULL;
}

int main() {
    pthread_t threads[10];
    int i;
    char urls[][100] = {"http://www.example1.com", "http://www.example2.com", "http://www.example3.com", "http://www.example4.com", "http://www.example5.com", "http://www.example6.com", "http://www.example7.com", "http://www.example8.com", "http://www.example9.com", "http://www.example10.com"};

    for(i = 0; i < 10; i++) {
        pthread_create(&threads[i], NULL, thread_func, (void *) urls[i]);
    }

    for(i = 0; i < 10; i++) {
        pthread_join(threads[i], NULL);
    }

    curl_global_cleanup();
    return 0;
}