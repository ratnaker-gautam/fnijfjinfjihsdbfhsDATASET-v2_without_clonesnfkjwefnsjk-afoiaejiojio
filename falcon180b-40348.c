//Falcon-180B DATASET v1.0 Category: Building a HTTP Client ; Style: enthusiastic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <curl/curl.h>

// Function for writing data to a file
size_t write_data(void *ptr, size_t size, size_t nmemb, FILE *stream) {
    return fwrite(ptr, size, nmemb, stream);
}

// Function for displaying progress
int progress_callback(void *clientp, curl_off_t dltotal, curl_off_t dlnow, curl_off_t ultotal, curl_off_t ulnow) {
    int id = *(int*)clientp;
    printf("Thread %d: Download progress: %ld bytes out of %ld\n", id, dlnow, dltotal);
    return 0;
}

int main() {
    CURL *curl;
    CURLcode res;
    FILE *fp;
    int i;
    char url[100];

    // Initialize cURL
    curl_global_init(CURL_GLOBAL_DEFAULT);
    curl = curl_easy_init();

    if(curl) {
        // Set the URL to download
        sprintf(url, "https://example.com/large_file.txt");

        // Open the file for writing
        fp = fopen("downloaded_file.txt", "wb");

        // Set the callback function for displaying progress
        curl_easy_setopt(curl, CURLOPT_NOPROGRESS, 0L);
        curl_easy_setopt(curl, CURLOPT_PROGRESSFUNCTION, progress_callback);
        curl_easy_setopt(curl, CURLOPT_PROGRESSDATA, (void*)&i);

        // Set the write function for saving the downloaded data
        curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, write_data);
        curl_easy_setopt(curl, CURLOPT_WRITEDATA, fp);

        // Perform the download
        res = curl_easy_perform(curl);

        // Check for errors
        if(res!= CURLE_OK) {
            printf("Download failed: %s\n", curl_easy_strerror(res));
        }

        // Close the file
        fclose(fp);

        // Clean up cURL
        curl_easy_cleanup(curl);
    }

    curl_global_cleanup();
    return 0;
}