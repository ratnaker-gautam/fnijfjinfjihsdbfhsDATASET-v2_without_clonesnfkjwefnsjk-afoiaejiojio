//Falcon-180B DATASET v1.0 Category: Building a HTTP Client ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <curl/curl.h>

struct MemoryStruct {
    char *memory;
    size_t size;
};

size_t WriteCallback(void *contents, size_t size, size_t nmemb, void *userp) {
    struct MemoryStruct *mem = (struct MemoryStruct*)userp;
    mem->size += size * nmemb;
    mem->memory = realloc(mem->memory, mem->size);
    if (mem->memory == NULL) {
        fprintf(stderr, "Failed to allocate memory\n");
        return 0;
    }
    memcpy(&(mem->memory[mem->size - size * nmemb]), contents, size * nmemb);
    return size * nmemb;
}

int main() {
    CURL *curl;
    CURLcode res;
    struct MemoryStruct chunk;
    char url[100];

    curl_global_init(CURL_GLOBAL_DEFAULT);
    curl = curl_easy_init();

    if (curl) {
        strcpy(url, "https://jsonplaceholder.typicode.com/posts");
        curl_easy_setopt(curl, CURLOPT_URL, url);
        curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, WriteCallback);
        curl_easy_setopt(curl, CURLOPT_WRITEDATA, &chunk);
        res = curl_easy_perform(curl);

        if (res!= CURLE_OK) {
            fprintf(stderr, "Failed to download data: %s\n", curl_easy_strerror(res));
        } else {
            printf("Data downloaded successfully\n");
            printf("Size of data: %ld\n", chunk.size);
            printf("Data:\n%s\n", chunk.memory);
        }

        curl_easy_cleanup(curl);
        curl_global_cleanup();
    }

    return 0;
}