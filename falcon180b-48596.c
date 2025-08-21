//Falcon-180B DATASET v1.0 Category: Building a HTTP Client ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <curl/curl.h>

// Callback function to write data to a file
size_t write_data(void *ptr, size_t size, size_t nmemb, FILE *stream) {
    return fwrite(ptr, size, nmemb, stream);
}

// Callback function to handle progress updates
int progress_callback(void *clientp, curl_off_t dltotal, curl_off_t dlnow, curl_off_t ultotal, curl_off_t ulnow) {
    double progress = (double)dlnow / (double)dltotal;
    printf("%.2f%%\r", progress * 100);
    return 0;
}

int main() {
    CURL *curl;
    FILE *fp;
    CURLcode res;

    // Initialize curl
    curl_global_init(CURL_GLOBAL_DEFAULT);
    curl = curl_easy_init();

    // Set the URL to download
    char url[100] = "http://example.com/file.txt";

    // Set the output file
    fp = fopen("output.txt", "wb");

    // Set the write callback
    curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, write_data);
    curl_easy_setopt(curl, CURLOPT_WRITEDATA, fp);

    // Set the progress callback
    curl_easy_setopt(curl, CURLOPT_NOPROGRESS, 0L);
    curl_easy_setopt(curl, CURLOPT_PROGRESSFUNCTION, progress_callback);
    curl_easy_setopt(curl, CURLOPT_PROGRESSDATA, NULL);

    // Set the URL
    curl_easy_setopt(curl, CURLOPT_URL, url);

    // Perform the download
    res = curl_easy_perform(curl);

    // Check for errors
    if(res!= CURLE_OK) {
        fprintf(stderr, "Failed to download file: %s\n", url);
    }

    // Cleanup
    curl_easy_cleanup(curl);
    curl_global_cleanup();
    fclose(fp);

    return 0;
}