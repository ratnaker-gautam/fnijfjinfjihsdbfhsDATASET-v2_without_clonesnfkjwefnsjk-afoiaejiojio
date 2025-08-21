//GPT-4o-mini DATASET v1.0 Category: Browser Plugin ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <pthread.h>
#include <curl/curl.h>

#define PLUGIN_VERSION "1.0"
#define BUFFER_SIZE 1024

typedef struct {
    char *url;
    char buffer[BUFFER_SIZE];
} FetchData;

void *fetch_url(void *arg) {
    FetchData *fetchData = (FetchData *)arg;
    CURL *curl;
    CURLcode res;

    curl_global_init(CURL_GLOBAL_DEFAULT);
    curl = curl_easy_init();
    if (curl) {
        curl_easy_setopt(curl, CURLOPT_URL, fetchData->url);
        curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, NULL);
        curl_easy_setopt(curl, CURLOPT_WRITEDATA, fetchData->buffer);
        curl_easy_setopt(curl, CURLOPT_FAILONERROR, 1L);
        
        res = curl_easy_perform(curl);
        if (res != CURLE_OK) {
            fprintf(stderr, "curl_easy_perform() failed: %s\n", curl_easy_strerror(res));
        }
        
        curl_easy_cleanup(curl);
    }
    curl_global_cleanup();
    pthread_exit(NULL);
}

void handle_data(const char *data) {
    // Just print out the data for demo purposes
    printf("Fetched data:\n%s\n", data);
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <URL>\n", argv[0]);
        return EXIT_FAILURE;
    }

    FetchData fetchData;
    fetchData.url = argv[1];
    memset(fetchData.buffer, '\0', sizeof(fetchData.buffer));

    pthread_t fetchThread;
    if (pthread_create(&fetchThread, NULL, fetch_url, &fetchData) != 0) {
        fprintf(stderr, "Error creating thread\n");
        return EXIT_FAILURE;
    }

    pthread_join(fetchThread, NULL);

    handle_data(fetchData.buffer);

    return EXIT_SUCCESS;
}