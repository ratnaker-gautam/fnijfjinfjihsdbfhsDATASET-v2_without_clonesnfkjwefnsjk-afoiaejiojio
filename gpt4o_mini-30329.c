//GPT-4o-mini DATASET v1.0 Category: Building a HTTP Client ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <curl/curl.h>

#define BUFFER_SIZE 4096

// Structure to hold the response data
struct response_buffer {
    char *data;
    size_t size;
};

// Function to initialize the response buffer
size_t write_callback(void *ptr, size_t size, size_t nmemb, struct response_buffer *buffer) {
    size_t total_size = size * nmemb;
    char *new_data = realloc(buffer->data, buffer->size + total_size + 1);
    
    if(new_data == NULL) {
        fprintf(stderr, "Failed to reallocate memory\n");
        return 0; // Indicate failure
    }

    buffer->data = new_data;
    memcpy(&(buffer->data[buffer->size]), ptr, total_size);
    buffer->size += total_size;
    buffer->data[buffer->size] = '\0'; // Null-terminate the string

    return total_size; // Indicate how many bytes were handled
}

// Function to perform the HTTP GET request
void perform_http_get(const char *url) {
    CURL *curl;
    CURLcode res;

    struct response_buffer response = {NULL, 0};

    curl_global_init(CURL_GLOBAL_DEFAULT); // Initialize cURL
    curl = curl_easy_init(); // Get a cURL handle
    
    if(curl) {
        // Set the URL for the request
        curl_easy_setopt(curl, CURLOPT_URL, url);
        // Set our callback function to handle the response
        curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, write_callback);
        curl_easy_setopt(curl, CURLOPT_WRITEDATA, &response);
        // Optionally set a user-agent to mimic a real browser
        curl_easy_setopt(curl, CURLOPT_USERAGENT, "Mozilla/5.0 (Linux; U; Android 4.0.3; Nexus One Build/IML74K) AppleWebKit/534.30 (KHTML, like Gecko) Version/4.0 Mobile Safari/534.30");
        
        // Perform the request
        res = curl_easy_perform(curl);
        
        // Check for errors
        if(res != CURLE_OK) {
            fprintf(stderr, "curl_easy_perform() failed: %s\n", curl_easy_strerror(res));
        } else {
            // Output the response data
            printf("%s\n", response.data);
        }

        // Clean up
        curl_easy_cleanup(curl);
    }

    // Free response buffer if it was allocated
    free(response.data);
    curl_global_cleanup(); // Cleanup global cURL state
}

// Main function
int main(int argc, char *argv[]) {
    if(argc < 2) {
        fprintf(stderr, "Usage: %s <URL>\n", argv[0]);
        return EXIT_FAILURE;
    }

    // Perform the HTTP GET request
    perform_http_get(argv[1]);

    return EXIT_SUCCESS;
}