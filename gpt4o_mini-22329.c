//GPT-4o-mini DATASET v1.0 Category: Building a IMAP Client ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <curl/curl.h>

#define BUFFER_SIZE 1024

struct MemoryStruct {
    char *memory;
    size_t size;
};

static size_t WriteCallback(void *contents, size_t size, size_t nmemb, void *userp) {
    size_t realsize = size * nmemb;
    struct MemoryStruct *mem = (struct MemoryStruct *)userp;

    char *ptr = realloc(mem->memory, mem->size + realsize + 1);
    if (ptr == NULL) {
        printf("Not enough memory (realloc returned NULL)\n");
        return 0; // Out of memory!
    }

    mem->memory = ptr;
    memcpy(&(mem->memory[mem->size]), contents, realsize);
    mem->size += realsize;
    mem->memory[mem->size] = 0;

    return realsize;
}

void init_memory_struct(struct MemoryStruct *mem) {
    mem->memory = malloc(1);  // initial memory allocation
    mem->size = 0;            // no data at this point
}

void free_memory_struct(struct MemoryStruct *mem) {
    free(mem->memory);
}

int main(void) {
    CURL *curl;
    CURLcode res;

    const char *username = "your_email@example.com";
    const char *password = "your_password";
    const char *imap_url = "imaps://imap.example.com/INBOX";

    struct MemoryStruct chunk;
    init_memory_struct(&chunk);

    curl_global_init(CURL_GLOBAL_DEFAULT);
    curl = curl_easy_init();
    
    if(curl) {
        curl_easy_setopt(curl, CURLOPT_URL, imap_url);
        curl_easy_setopt(curl, CURLOPT_ERRORBUFFER, chunk.memory);
        curl_easy_setopt(curl, CURLOPT_USERNAME, username);
        curl_easy_setopt(curl, CURLOPT_PASSWORD, password);
        
        // Set the write callback to handle the data
        curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, WriteCallback);
        curl_easy_setopt(curl, CURLOPT_WRITEDATA, (void *)&chunk);

        // Perform the request, res will get the return code
        res = curl_easy_perform(curl);

        // Check for errors
        if(res != CURLE_OK) {
            fprintf(stderr, "curl_easy_perform() failed: %s\n", curl_easy_strerror(res));
        } else {
            printf("%lu bytes retrieved: \n%s\n", (unsigned long)chunk.size, chunk.memory);
        }

        // Cleanup
        curl_easy_cleanup(curl);
    } else {
        fprintf(stderr, "Curl initialization failed!\n");
    }

    free_memory_struct(&chunk);
    curl_global_cleanup();
    
    return 0;
}