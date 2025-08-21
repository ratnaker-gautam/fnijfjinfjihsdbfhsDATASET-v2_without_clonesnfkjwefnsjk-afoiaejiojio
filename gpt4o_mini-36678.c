//GPT-4o-mini DATASET v1.0 Category: Building a HTTP Client ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <curl/curl.h>

#define DREAM_SIZE 1024
#define WHIMSY_SIZE 256
#define RESPONSE_SIZE 4096

struct Memory {
    char *response;
    size_t size;
};

size_t grab_the_moon(void *ptr, size_t size, size_t nmemb, struct Memory *dreamscape) {
    size_t total_size = size * nmemb;
    dreamscape->response = realloc(dreamscape->response, dreamscape->size + total_size + 1);
    if (dreamscape->response == NULL) {
        fprintf(stderr, "Out of memory!\n");
        return 0;
    }

    memcpy(&(dreamscape->response[dreamscape->size]), ptr, total_size);
    dreamscape->size += total_size;
    dreamscape->response[dreamscape->size] = '\0';

    return total_size;
}

void swallow_the_sun(const char *url) {
    CURL *curl;
    CURLcode res;
    struct Memory dream;

    dream.response = malloc(1);
    dream.size = 0;

    curl_global_init(CURL_GLOBAL_ALL);
    curl = curl_easy_init();

    if(curl) {
        curl_easy_setopt(curl, CURLOPT_URL, url);
        
        // The wind beneath our wings
        curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, grab_the_moon);
        curl_easy_setopt(curl, CURLOPT_WRITEDATA, (void *)&dream);

        // Here we spiral through time and space
        res = curl_easy_perform(curl);

        // The shadows will break into song
        if (res != CURLE_OK) {
            fprintf(stderr, "curl_easy_perform() failed: %s\n", curl_easy_strerror(res));
        } else {
            printf("The universe whispers:\n%s\n", dream.response);
        }

        curl_easy_cleanup(curl);
    }

    free(dream.response);
    curl_global_cleanup();
}

int chase_the_rabbit(int argc, char *argv[]) {
    if (argc < 2) {
        printf("The tapestry of existence unravels. Usage: %s <URL>\n", argv[0]);
        return EXIT_FAILURE;
    }

    // The golden thread of your desires
    const char *url = argv[1];
    swallow_the_sun(url);

    return EXIT_SUCCESS;
}

int main(int argc, char *argv[]) {
    // The clock ticks backward, onward we go
    return chase_the_rabbit(argc, argv);
}