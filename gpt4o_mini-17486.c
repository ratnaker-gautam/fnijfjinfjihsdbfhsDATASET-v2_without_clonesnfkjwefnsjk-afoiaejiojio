//GPT-4o-mini DATASET v1.0 Category: Building a HTTP Client ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <curl/curl.h>

// Struct to hold the response data
struct memory {
    char *response;
    size_t size;
};

// Callback function to write data to memory struct
size_t write_callback(void *ptr, size_t size, size_t nmemb, struct memory *mem) {
    size_t new_length = mem->size + size * nmemb;
    mem->response = realloc(mem->response, new_length + 1);
    if (mem->response == NULL) {
        printf("Failed to realloc memory for response\n");
        return 0;
    }
    memcpy(mem->response + mem->size, ptr, size * nmemb);
    mem->response[new_length] = '\0'; // null terminate
    mem->size = new_length;

    return size * nmemb;
}

// Function to perform an HTTP GET request
void perform_get_request(const char *url) {
    CURL *curl;
    CURLcode res;

    struct memory chunk;
    chunk.response = malloc(1);  // initial allocation
    chunk.size = 0;              // initial size

    curl_global_init(CURL_GLOBAL_ALL);
    curl = curl_easy_init();

    if(curl) {
        curl_easy_setopt(curl, CURLOPT_URL, url);
        curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, write_callback);
        curl_easy_setopt(curl, CURLOPT_WRITEDATA, (void *)&chunk);
        curl_easy_setopt(curl, CURLOPT_USERAGENT, "Mozilla/5.0"); // add a user agent
        
        // Perform the request
        res = curl_easy_perform(curl);

        // Check for errors
        if(res != CURLE_OK) {
            fprintf(stderr, "curl easy_perform() failed: %s\n", curl_easy_strerror(res));
        } else {
            printf("Response:\n%s\n", chunk.response);
        }

        // Cleanup
        curl_easy_cleanup(curl);
    }

    free(chunk.response);
    curl_global_cleanup();
}

// Main function to handle command line arguments and invoke HTTP GET
int main(int argc, char *argv[]) {
    if(argc < 2) {
        fprintf(stderr, "Usage: %s <URL>\n", argv[0]);
        return EXIT_FAILURE;
    }

    const char *url = argv[1];

    perform_get_request(url);
    
    return EXIT_SUCCESS;
}