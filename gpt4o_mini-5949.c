//GPT-4o-mini DATASET v1.0 Category: Browser Plugin ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <curl/curl.h>

#define PLUGIN_NAME "KnuthsBrowserPlugin"
#define VERSION "1.0"

typedef struct {
    char *data;
    size_t size;
} MemoryBlock;

static size_t WriteMemoryCallback(void *ptr, size_t size, size_t nmemb, MemoryBlock *mem) {
    size_t realsize = size * nmemb;
    mem->data = realloc(mem->data, mem->size + realsize + 1);
    if (mem->data == NULL) {
        printf("Not enough memory\n");
        return 0;
    }
    memcpy(&(mem->data[mem->size]), ptr, realsize);
    mem->size += realsize;
    mem->data[mem->size] = 0;
    return realsize;
}

void fetch_data(const char *url) {
    CURL *curl;
    CURLcode res;
    MemoryBlock chunk = {NULL, 0};

    curl_global_init(CURL_GLOBAL_DEFAULT);
    curl = curl_easy_init();
    if(curl) {
        curl_easy_setopt(curl, CURLOPT_URL, url);
        curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, WriteMemoryCallback);
        curl_easy_setopt(curl, CURLOPT_WRITEDATA, (void *)&chunk);
        curl_easy_setopt(curl, CURLOPT_USERAGENT, PLUGIN_NAME "/" VERSION);
        res = curl_easy_perform(curl);

        if(res != CURLE_OK) {
            fprintf(stderr, "curl_easy_perform() failed: %s\n", curl_easy_strerror(res));
        } else {
            printf("Received Data: %s\n", chunk.data);
        }

        free(chunk.data);
        curl_easy_cleanup(curl);
    }

    curl_global_cleanup();
}

void print_help() {
    printf("Usage: %s <url>\n", PLUGIN_NAME);
    printf("Version: %s\n", VERSION);
    printf("A simple browser plugin to fetch and display content from a URL.\n");
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        print_help();
        return EXIT_FAILURE;
    }

    const char *url = argv[1];
    
    // Mimicking Donald Knuth's use of structured programming.
    printf("Starting %s...\n", PLUGIN_NAME);
    fetch_data(url);
    printf("Done fetching data.\n");

    return EXIT_SUCCESS;
}