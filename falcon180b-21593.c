//Falcon-180B DATASET v1.0 Category: Building a HTTP Client ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#include <curl/curl.h>

#define BUFFER_SIZE 1024

// Function to write data to a file
size_t write_data(void *ptr, size_t size, size_t nmemb, FILE *stream) {
    size_t written = fwrite(ptr, size, nmemb, stream);
    return written;
}

// Function to handle response data
size_t handle_response(void *ptr, size_t size, size_t nmemb, void *userp) {
    FILE *file = (FILE *)userp;
    size_t written = fwrite(ptr, size, nmemb, file);
    return written;
}

int main(int argc, char *argv[]) {
    if (argc!= 4) {
        printf("Usage: %s <HTTP method> <URL> <output file>\n", argv[0]);
        return -1;
    }

    CURL *curl;
    FILE *file;
    curl_global_init(CURL_GLOBAL_DEFAULT);
    curl = curl_easy_init();

    if (curl) {
        char *method = argv[1];
        char *url = argv[2];
        char *filename = argv[3];

        file = fopen(filename, "wb");
        if (!file) {
            printf("Error opening file %s\n", filename);
            return -1;
        }

        curl_easy_setopt(curl, CURLOPT_URL, url);
        curl_easy_setopt(curl, CURLOPT_CUSTOMREQUEST, method);
        curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, handle_response);
        curl_easy_setopt(curl, CURLOPT_WRITEDATA, file);

        CURLcode res = curl_easy_perform(curl);
        if (res!= CURLE_OK) {
            printf("Error performing request: %s\n", curl_easy_strerror(res));
            fclose(file);
            curl_easy_cleanup(curl);
            curl_global_cleanup();
            return -1;
        }

        fclose(file);
        curl_easy_cleanup(curl);
        curl_global_cleanup();
    }

    return 0;
}