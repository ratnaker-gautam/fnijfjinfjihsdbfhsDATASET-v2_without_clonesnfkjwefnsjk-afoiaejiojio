//Falcon-180B DATASET v1.0 Category: Building a HTTP Client ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <curl/curl.h>
#include <pthread.h>

// Callback function for writing response to file
size_t write_data(void *ptr, size_t size, size_t nmemb, FILE *stream) {
    return fwrite(ptr, size, nmemb, stream);
}

// Function to perform HTTP GET request
void *do_get(void *arg) {
    char *url = (char *) arg;
    CURL *curl;
    CURLcode res;

    curl_global_init(CURL_GLOBAL_DEFAULT);
    curl = curl_easy_init();

    if(curl) {
        curl_easy_setopt(curl, CURLOPT_URL, url);
        curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, write_data);
        curl_easy_setopt(curl, CURLOPT_WRITEDATA, stdout);

        res = curl_easy_perform(curl);
        if(res!= CURLE_OK)
            fprintf(stderr, "curl_easy_perform() failed: %s\n",
                    curl_easy_strerror(res));

        curl_easy_cleanup(curl);
    }

    return NULL;
}

int main(int argc, char *argv[]) {
    pthread_t threads[10];
    char urls[10][100];
    int i;

    for(i = 0; i < 10; i++) {
        sprintf(urls[i], "http://example.com/page%d", i+1);
        pthread_create(&threads[i], NULL, do_get, (void *) urls[i]);
    }

    for(i = 0; i < 10; i++) {
        pthread_join(threads[i], NULL);
    }

    curl_global_cleanup();
    return 0;
}