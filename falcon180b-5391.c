//Falcon-180B DATASET v1.0 Category: Building a HTTP Client ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <curl/curl.h>

// Function to write data to a file
size_t write_data(void *ptr, size_t size, size_t nmemb, FILE *stream) {
    size_t written = fwrite(ptr, size, nmemb, stream);
    return written;
}

// Function to display progress
int progress_callback(void *clientp, curl_off_t dltotal, curl_off_t dlnow, curl_off_t ultotal, curl_off_t ulnow) {
    int id = *((int*)clientp);
    printf("Thread %d: Download progress: %ld of %ld bytes (%d%%)\n", id, dlnow, dltotal, (int)(dlnow * 100 / dltotal));
    return 0;
}

int main() {
    CURL *curl;
    FILE *fp;
    CURLcode res;

    // Initialize curl
    curl_global_init(CURL_GLOBAL_DEFAULT);
    curl = curl_easy_init();

    if (curl) {
        // Set url to download
        curl_easy_setopt(curl, CURLOPT_URL, "https://example.com/file.txt");

        // Set write function
        curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, write_data);

        // Open file for writing
        fp = fopen("output.txt", "wb");
        if (!fp) {
            fprintf(stderr, "Failed to open file for writing\n");
            exit(1);
        }

        // Set file pointer for write function
        curl_easy_setopt(curl, CURLOPT_WRITEDATA, fp);

        // Set progress callback
        int thread_id = 0;
        curl_easy_setopt(curl, CURLOPT_NOPROGRESS, 0);
        curl_easy_setopt(curl, CURLOPT_PROGRESSFUNCTION, progress_callback);
        curl_easy_setopt(curl, CURLOPT_PROGRESSDATA, &thread_id);

        // Perform download
        res = curl_easy_perform(curl);
        if (res!= CURLE_OK) {
            fprintf(stderr, "Download failed: %s\n", curl_easy_strerror(res));
        } else {
            printf("Download completed successfully\n");
        }

        // Close file
        fclose(fp);

        // Cleanup curl
        curl_easy_cleanup(curl);
    }

    // Cleanup curl global
    curl_global_cleanup();

    return 0;
}