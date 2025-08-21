//GPT-4o-mini DATASET v1.0 Category: Building a HTTP Client ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <curl/curl.h>

#define BUFFER_SIZE 4096

// Structure to hold the response data
struct MemoryStruct {
    char *memory;
    size_t size;
};

// Callback function to write data from libcurl to our structure
static size_t WriteMemoryCallback(void *contents, size_t size, size_t nmemb, struct MemoryStruct *userp) {
    size_t total_size = size * nmemb;
    char *ptr = realloc(userp->memory, userp->size + total_size + 1);

    if (ptr == NULL) {
        printf("Not enough memory!\n");
        return 0; // Return 0 to indicate failure
    }

    userp->memory = ptr;
    memcpy(&(userp->memory[userp->size]), contents, total_size);
    userp->size += total_size;
    userp->memory[userp->size] = 0; // Null terminate the string

    return total_size;
}

// Function to perform the HTTP GET request
void http_get(const char *url) {
    CURL *curl;
    CURLcode res;
    
    struct MemoryStruct chunk;
    chunk.memory = malloc(1); // initial allocation
    chunk.size = 0; // no data at this point

    if (chunk.memory == NULL) {
        fprintf(stderr, "Failed to allocate memory for response.\n");
        return;
    }

    curl_global_init(CURL_GLOBAL_DEFAULT);
    curl = curl_easy_init();

    if (curl) {
        curl_easy_setopt(curl, CURLOPT_URL, url);
        curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, WriteMemoryCallback);
        curl_easy_setopt(curl, CURLOPT_WRITEDATA, (void *)&chunk);
        curl_easy_setopt(curl, CURLOPT_USERAGENT, "libcurl-agent/1.0");

        // Perform the request, res will get the return code
        res = curl_easy_perform(curl);
        
        // Check for errors
        if (res != CURLE_OK) {
            fprintf(stderr, "curl_easy_perform() failed: %s\n", curl_easy_strerror(res));
        } else {
            // Successfully received the response
            printf("%s\n", chunk.memory);
        }

        // Cleanup
        curl_easy_cleanup(curl);
    } else {
        fprintf(stderr, "Failed to initialize curl.\n");
    }

    free(chunk.memory);
    curl_global_cleanup();
}

int main(int argc, char **argv) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <URL>\n", argv[0]);
        return EXIT_FAILURE;
    }

    const char *url = argv[1];
    http_get(url);

    return EXIT_SUCCESS;
}