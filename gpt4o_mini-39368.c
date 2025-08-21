//GPT-4o-mini DATASET v1.0 Category: Internet Speed Test Application ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <curl/curl.h>
#include <time.h>

// Function to perform a speed test for downloading
double download_speed_test(const char *url) {
    CURL *curl;
    CURLcode res;
    double speed = 0.0;

    curl = curl_easy_init();
    if(curl) {
        curl_easy_setopt(curl, CURLOPT_URL, url);
        curl_easy_setopt(curl, CURLOPT_NOBODY, 1L); // We don't need the body
        curl_easy_setopt(curl, CURLOPT_TIMEOUT, 10L);

        // Perform the request, res will get the return code
        res = curl_easy_perform(curl);

        if(res == CURLE_OK) {
            curl_easy_getinfo(curl, CURLINFO_SPEED_DOWNLOAD, &speed);
            printf("Download Speed: %.3f bytes/sec\n", speed);
        } else {
            fprintf(stderr, "Download Speed Test failed: %s\n", curl_easy_strerror(res));
        }

        // Cleanup 
        curl_easy_cleanup(curl);
    }
    
    return speed;
}

// Function to perform a speed test for uploading
double upload_speed_test(const char *url) {
    CURL *curl;
    CURLcode res;
    double speed = 0.0;

    curl = curl_easy_init();
    if(curl) {
        // Create a simple data to upload
        const char *data = "This is a test data to measure upload speed.";
        
        curl_easy_setopt(curl, CURLOPT_URL, url);
        curl_easy_setopt(curl, CURLOPT_UPLOAD, 1L);
        curl_easy_setopt(curl, CURLOPT_READDATA, (void *)data);
        curl_easy_setopt(curl, CURLOPT_INFILESIZE, (long)strlen(data));
        curl_easy_setopt(curl, CURLOPT_CONNECTTIMEOUT, 10L);
        
        // Perform the request
        res = curl_easy_perform(curl);
        
        if(res == CURLE_OK) {
            curl_easy_getinfo(curl, CURLINFO_SPEED_UPLOAD, &speed);
            printf("Upload Speed: %.3f bytes/sec\n", speed);
        } else {
            fprintf(stderr, "Upload Speed Test failed: %s\n", curl_easy_strerror(res));
        }

        // Cleanup 
        curl_easy_cleanup(curl);
    }
    
    return speed;
}

// Function to simulate a ping test.
void ping_test(const char *domain) {
    char command[256];
    printf("Pinging %s...\n", domain);
    snprintf(command, sizeof(command), "ping -c 4 %s", domain);
    system(command);
}

int main(void) {
    // Initialize curl
    curl_global_init(CURL_GLOBAL_DEFAULT);

    // Welcome Message
    printf("Welcome to the Internet Speed Test Application!\n\n");

    // Ping Test
    ping_test("google.com");

    // Speed Tests
    printf("\nStarting download speed test...\n");
    download_speed_test("http://speed.hetzner.de/100MB.bin");

    printf("\nStarting upload speed test...\n");
    upload_speed_test("http://httpbin.org/post");

    // Cleanup
    curl_global_cleanup();
    
    // Farewell Message
    printf("\nThank you for using the Internet Speed Test App. Happy browsing!\n");
    
    return 0;
}