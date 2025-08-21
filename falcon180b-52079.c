//Falcon-180B DATASET v1.0 Category: Building a HTTP Client ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <curl/curl.h>

struct MemoryStruct {
    char *memory;
    size_t size;
};

size_t WriteCallback(void *contents, size_t size, size_t nmemb, void *userp)
{
    ((struct MemoryStruct*)userp)->memory = realloc(((struct MemoryStruct*)userp)->memory, ((struct MemoryStruct*)userp)->size + size * nmemb);
    if (((struct MemoryStruct*)userp)->memory == NULL) {
        printf("Error: Memory allocation failed\n");
        exit(1);
    }
    memcpy(((struct MemoryStruct*)userp)->memory + ((struct MemoryStruct*)userp)->size, contents, size * nmemb);
    ((struct MemoryStruct*)userp)->size += size * nmemb;
    return nmemb;
}

int main()
{
    CURL *curl;
    CURLcode res;
    struct MemoryStruct chunk;

    curl_global_init(CURL_GLOBAL_DEFAULT);
    curl = curl_easy_init();

    if (curl) {
        chunk.memory = malloc(1);
        chunk.size = 0;

        curl_easy_setopt(curl, CURLOPT_URL, "https://www.example.com");
        curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, WriteCallback);
        curl_easy_setopt(curl, CURLOPT_WRITEDATA, &chunk);

        res = curl_easy_perform(curl);
        if (res!= CURLE_OK) {
            printf("Error: %s\n", curl_easy_strerror(res));
        } else {
            printf("Response: %s\n", chunk.memory);
        }

        curl_easy_cleanup(curl);
        free(chunk.memory);
    }

    curl_global_cleanup();
    return 0;
}