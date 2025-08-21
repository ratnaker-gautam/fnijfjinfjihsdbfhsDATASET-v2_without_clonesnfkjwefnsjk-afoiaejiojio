//Falcon-180B DATASET v1.0 Category: Building a HTTP Client ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pthread.h>
#include <curl/curl.h>

// Callback function for writing response data to a file
size_t write_data(void *ptr, size_t size, size_t nmemb, FILE *stream) {
    return fwrite(ptr, size, nmemb, stream);
}

// Function to perform HTTP GET request in a separate thread
void *do_http_get(void *arg) {
    const char *url = (const char *) arg;

    // Initialize curl
    CURL *curl;
    CURLcode res;
    curl_global_init(CURL_GLOBAL_DEFAULT);
    curl = curl_easy_init();

    if(curl) {
        // Set URL to fetch
        curl_easy_setopt(curl, CURLOPT_URL, url);

        // Set callback function for writing response data to a file
        FILE *fp = fopen("response.txt", "wb");
        curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, write_data);
        curl_easy_setopt(curl, CURLOPT_WRITEDATA, fp);

        // Perform the request, res will get the return code
        res = curl_easy_perform(curl);

        // Check for errors
        if(res!= CURLE_OK)
            fprintf(stderr, "curl_easy_perform() failed: %s\n",
                    curl_easy_strerror(res));

        // Cleanup curl
        curl_easy_cleanup(curl);
        fclose(fp);
    }

    return NULL;
}

int main() {
    pthread_t thread_id;

    // Create a new thread for performing HTTP GET request
    pthread_create(&thread_id, NULL, do_http_get, "http://example.com");

    // Wait for the thread to finish
    pthread_join(thread_id, NULL);

    return 0;
}