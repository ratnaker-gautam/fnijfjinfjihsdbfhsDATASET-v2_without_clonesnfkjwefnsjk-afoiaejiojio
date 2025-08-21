//GPT-4o-mini DATASET v1.0 Category: Building a HTTP Client ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <curl/curl.h>

#define USER_AGENT "SecureHTTPClient/1.0"
#define TIMEOUT 10L

typedef struct {
    char *memory;
    size_t size;
} ResponseData;

// Callback function to write response data into memory
size_t WriteMemoryCallback(void *ptr, size_t size, size_t nmemb, ResponseData *data) {
    size_t realsize = size * nmemb;

    char *ptr_new = realloc(data->memory, data->size + realsize + 1);
    if (ptr_new == NULL) {
        printf("Not enough memory (realloc returned NULL)\n");
        return 0;
    }

    data->memory = ptr_new;
    memcpy(&(data->memory[data->size]), ptr, realsize);
    data->size += realsize;
    data->memory[data->size] = 0; // Null-terminate the string

    return realsize;
}

// Function to initialize the response data
void init_response_data(ResponseData *data) {
    data->memory = malloc(1); // Initial memory allocation
    data->size = 0;           // No data at this point
}

// Function to free response data
void free_response_data(ResponseData *data) {
    free(data->memory);
    data->memory = NULL;
    data->size = 0;
}

// Function to perform the HTTP GET request
void perform_get_request(const char *url) {
    CURL *curl;
    CURLcode res;
    ResponseData data;

    init_response_data(&data);

    curl_global_init(CURL_GLOBAL_DEFAULT);
    curl = curl_easy_init();
    if (curl) {
        curl_easy_setopt(curl, CURLOPT_URL, url);
        curl_easy_setopt(curl, CURLOPT_USERAGENT, USER_AGENT);
        curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, WriteMemoryCallback);
        curl_easy_setopt(curl, CURLOPT_WRITEDATA, (void *)&data);
        curl_easy_setopt(curl, CURLOPT_TIMEOUT, TIMEOUT);
        curl_easy_setopt(curl, CURLOPT_FOLLOWLOCATION, 1L); // Follow redirects

        // Perform the request
        res = curl_easy_perform(curl);
        if (res != CURLE_OK) {
            fprintf(stderr, "curl_easy_perform() failed: %s\n", curl_easy_strerror(res));
        } else {
            printf("Response data:\n%s\n", data.memory);
        }

        // Cleanup
        curl_easy_cleanup(curl);
    } else {
        fprintf(stderr, "Could not initialize curl\n");
    }

    curl_global_cleanup();
    free_response_data(&data);
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        fprintf(stderr, "Usage: %s <URL>\n", argv[0]);
        return EXIT_FAILURE;
    }

    const char *url = argv[1];

    // Perform the HTTP GET request
    perform_get_request(url);

    return EXIT_SUCCESS;
}