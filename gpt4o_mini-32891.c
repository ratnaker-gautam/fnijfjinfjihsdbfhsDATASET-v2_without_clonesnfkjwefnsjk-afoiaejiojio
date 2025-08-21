//GPT-4o-mini DATASET v1.0 Category: Internet Speed Test Application ; Style: energetic
#include <stdio.h>
#include <stdlib.h>
#include <curl/curl.h>
#include <time.h>

// Callback function to write data
size_t write_callback(void *ptr, size_t size, size_t nmemb, FILE *stream) {
    // Just to ensure the data is processed
    return size * nmemb;
}

// Function to perform speed test
void speed_test(const char *url) {
    CURL *curl;
    CURLcode res;

    // Variables to hold download speed info
    double speed;
    double total_time;
    
    // Initialize a CURL session
    curl = curl_easy_init();
    
    if(curl) {
        // Set the URL for the speed test
        curl_easy_setopt(curl, CURLOPT_URL, url);
        
        // Set callback function to write data
        curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, write_callback);
        
        // Make it silent to avoid unnecessary output
        curl_easy_setopt(curl, CURLOPT_NOPROGRESS, 1L);
        
        // Perform the speed test
        res = curl_easy_perform(curl);
        
        // Check for errors
        if(res != CURLE_OK) {
            fprintf(stderr, "curl_easy_perform() failed: %s\n", curl_easy_strerror(res));
        } else {
            // Get the download speed and total time taken
            curl_easy_getinfo(curl, CURLINFO_SPEED_DOWNLOAD, &speed);
            curl_easy_getinfo(curl, CURLINFO_TOTAL_TIME, &total_time);
            
            // Print results
            printf("🎉 Speed Test Completed! 🎉\n");
            printf("💨 Download speed: %.2f bytes/sec\n", speed);
            printf("🕒 Time taken: %.2f seconds\n", total_time);
        }
        
        // Clean up
        curl_easy_cleanup(curl);
    }
}

// Main function
int main() {
    printf("🌟 Welcome to the Ultimate C Internet Speed Test! 🌟\n");
    printf("🏁 Let's get your internet speed tested in a flash! 🏁\n\n");

    // URL of a large file to test download speed
    const char *test_url = "http://speed.hetzner.de/100MB.bin"; // Change URL for testing
    speed_test(test_url);

    printf("\n✅ Test complete! If you're happy with the result, go surf the web! ✅\n");
    return 0;
}