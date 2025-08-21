//GEMINI-pro DATASET v1.0 Category: Building a HTTP Client ; Style: light-weight
#include <curl/curl.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>

#define BUFFER_SIZE 8192

struct curl_response {
    size_t length;
    char *data;
};

size_t curl_callback(void *buffer, size_t size, size_t nmemb, void *userptr) {
    struct curl_response *response = (struct curl_response *)userptr;
    size_t new_length = response->length + (size * nmemb);
    response->length = new_length;
    response->data = realloc(response->data, new_length + 1);
    memcpy(response->data + response->length - (size * nmemb), buffer, size * nmemb);
    response->data[new_length] = '\0';
    return size * nmemb;
}

int main() {
    CURL *curl = curl_easy_init();
    struct curl_slist *headers = NULL;
    struct curl_response response = {0, NULL};

    // Set the URL to fetch
    curl_easy_setopt(curl, CURLOPT_URL, "https://example.com");

    // Set the callback function to receive the response
    curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, curl_callback);
    curl_easy_setopt(curl, CURLOPT_WRITEDATA, &response);

    // Add custom headers to the request
    headers = curl_slist_append(headers, "Accept: application/json");
    headers = curl_slist_append(headers, "Content-Type: application/json");
    curl_easy_setopt(curl, CURLOPT_HTTPHEADER, headers);

    // Perform the request
    CURLcode res = curl_easy_perform(curl);
    if (res != CURLE_OK) {
        fprintf(stderr, "Error sending request: %s\n", curl_easy_strerror(res));
        curl_easy_cleanup(curl);
        curl_slist_free_all(headers);
        free(response.data);
        return EXIT_FAILURE;
    }

    // Get the response body
    printf("Response: %s\n", response.data);

    // Cleanup
    curl_easy_cleanup(curl);
    curl_slist_free_all(headers);
    free(response.data);

    return EXIT_SUCCESS;
}