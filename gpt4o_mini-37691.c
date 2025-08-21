//GPT-4o-mini DATASET v1.0 Category: Internet Speed Test Application ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <curl/curl.h>

#define MAX_URL_LENGTH 256
#define BUFFER_SIZE 1024

typedef struct {
    char url[MAX_URL_LENGTH];
    long download_speed;
    long upload_speed;
} SpeedTestResult;

void perform_speed_test(SpeedTestResult *result) {
    CURL *curl;
    CURLcode res;
    double download_time, upload_time;

    // Initialize curl
    curl = curl_easy_init();
    if(curl) {
        // Set the URL for download and obtain download speed
        curl_easy_setopt(curl, CURLOPT_URL, result->url);
        curl_easy_setopt(curl, CURLOPT_NOPROGRESS, 1L);
        curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, NULL);
        curl_easy_setopt(curl, CURLOPT_WRITEDATA, NULL);
        
        // Start download test
        clock_t start = clock();
        res = curl_easy_perform(curl);
        clock_t end = clock();
        
        if(res == CURLE_OK) {
            curl_easy_getinfo(curl, CURLINFO_SPEED_DOWNLOAD, &result->download_speed);
            download_time = (double)(end - start) / CLOCKS_PER_SEC;
            printf("Downloaded %.3f MB in %f seconds\n", result->download_speed / 125000.0, download_time);
        } else {
            fprintf(stderr, "Download test failed: %s\n", curl_easy_strerror(res));
        }

        // Set the URL for upload and obtain upload speed
        curl_easy_setopt(curl, CURLOPT_UPLOAD, 1L);
        const char *data = "Test data for upload";
        curl_easy_setopt(curl, CURLOPT_READDATA, data);
        curl_easy_setopt(curl, CURLOPT_INFILESIZE, (long)strlen(data));
        
        // Start upload test
        start = clock();
        res = curl_easy_perform(curl);
        end = clock();
        
        if(res == CURLE_OK) {
            curl_easy_getinfo(curl, CURLINFO_SPEED_UPLOAD, &result->upload_speed);
            upload_time = (double)(end - start) / CLOCKS_PER_SEC;
            printf("Uploaded %.3f MB in %f seconds\n", result->upload_speed / 125000.0, upload_time);
        } else {
            fprintf(stderr, "Upload test failed: %s\n", curl_easy_strerror(res));
        }
        
        // Cleanup curl
        curl_easy_cleanup(curl);
    }
}

void display_speed_test_result(SpeedTestResult result) {
    printf("\n--- Internet Speed Test Results ---\n");
    printf("Download Speed: %ld bytes/sec\n", result.download_speed);
    printf("Upload Speed: %ld bytes/sec\n", result.upload_speed);
    printf("------------------------------------\n");
}

int main() {
    SpeedTestResult result;
    
    // The URL to test (you can replace this with any endpoint)
    strncpy(result.url, "http://speed.hetzner.de/100MB.bin", MAX_URL_LENGTH);
    
    printf("Sherlock Holmes Internet Speed Test\n");
    printf("By your humble servant, Dr. Watson.\n");
    
    // Perform the speed test
    perform_speed_test(&result);
    
    // Display results
    display_speed_test_result(result);

    return 0;
}