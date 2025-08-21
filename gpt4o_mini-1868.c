//GPT-4o-mini DATASET v1.0 Category: Internet Speed Test Application ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <curl/curl.h>
#include <time.h>

#define URL "http://speed.hetzner.de/100MB.bin" // A file to download for testing
#define UPLOAD_URL "http://posttestserver.com/posttest/upload" // A test upload URL

size_t write_callback(void *ptr, size_t size, size_t nmemb, void *userdata) {
    // This function will be called to handle the incoming data
    return size * nmemb; // We discard the data we receive
}

double measure_download_speed(CURL *curl) {
    double speed = 0.0;
    CURLcode res;

    curl_easy_setopt(curl, CURLOPT_URL, URL);
    curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, write_callback);
    curl_easy_setopt(curl, CURLOPT_NOPROGRESS, 0L); // Enable progress meter
    curl_easy_setopt(curl, CURLOPT_TIMEOUT, 30L); // 30 second timeout

    res = curl_easy_perform(curl);

    if (res == CURLE_OK) {
        curl_easy_getinfo(curl, CURLINFO_SPEED_DOWNLOAD, &speed);
    } else {
        fprintf(stderr, "Download failed: %s\n", curl_easy_strerror(res));
    }

    return speed;
}

double measure_upload_speed(CURL *curl) {
    const char *data = "test data"; // Data to be uploaded
    double speed = 0.0;
    CURLcode res;

    curl_easy_setopt(curl, CURLOPT_URL, UPLOAD_URL);
    curl_easy_setopt(curl, CURLOPT_POSTFIELDS, data);
    curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, write_callback);
    curl_easy_setopt(curl, CURLOPT_NOPROGRESS, 0L); // Enable progress meter
    curl_easy_setopt(curl, CURLOPT_TIMEOUT, 30L); // 30 second timeout

    res = curl_easy_perform(curl);

    if (res == CURLE_OK) {
        curl_easy_getinfo(curl, CURLINFO_SPEED_UPLOAD, &speed);
    } else {
        fprintf(stderr, "Upload failed: %s\n", curl_easy_strerror(res));
    }

    return speed;
}

int main(void) {
    CURL *curl;
    curl = curl_easy_init();
    
    if(curl) {
        printf("Starting speed test...\n");

        // Measure download speed
        printf("Measuring download speed...\n");
        double download_speed = measure_download_speed(curl);
        printf("Download Speed: %.2f bytes/sec\n", download_speed);

        // Measure upload speed
        printf("Measuring upload speed...\n");
        double upload_speed = measure_upload_speed(curl);
        printf("Upload Speed: %.2f bytes/sec\n", upload_speed);

        curl_easy_cleanup(curl);
    } else {
        fprintf(stderr, "Failed to initialize CURL.\n");
        return 1;
    }

    return 0;
}