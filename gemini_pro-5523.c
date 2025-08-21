//GEMINI-pro DATASET v1.0 Category: Website Uptime Monitor ; Style: enthusiastic
// C Website Uptime Monitor: Guarding Your Online Presence

#include <stdio.h>
#include <stdlib.h>
#include <curl/curl.h>
#include <time.h>

// Our fearless uptime watchdog
typedef struct watchdog_t {
    char* url; // The website we're monitoring
    time_t last_checked; // When did we last check the site?
    int check_interval; // How often should we check?
    int consecutive_failures; // How many times has the site failed?
    int max_failures; // How many failures should we tolerate?
} watchdog_t;

// Check if a website is up and running
int check_uptime(watchdog_t* watchdog) {
    CURL *curl; // Our trusty HTTP traffic director
    CURLcode res; // The status of our HTTP request
    char error_buffer[CURL_ERROR_SIZE]; // Where error messages go
    long response_code; // The HTTP response code we get

    // Initialize our CURL
    curl = curl_easy_init();
    if (curl == NULL) {
        printf("Error initializing CURL!\n");
        return -1;
    }
    
    // Set our URL and error buffer
    curl_easy_setopt(curl, CURLOPT_URL, watchdog->url);
    curl_easy_setopt(curl, CURLOPT_ERRORBUFFER, error_buffer);
    
    // Make our request
    res = curl_easy_perform(curl);
    if (res != CURLE_OK) {
        printf("Error checking website: %s\n", error_buffer);
        curl_easy_cleanup(curl);
        return -1;
    }

    // Get the response code
    curl_easy_getinfo(curl, CURLINFO_RESPONSE_CODE, &response_code);

    // Cleanup our CURL
    curl_easy_cleanup(curl);
    
    // Check the response code
    if (response_code != 200) {
        printf("Website not responding! Response code: %ld\n", response_code);
        watchdog->consecutive_failures++;
    } else {
        printf("Website is up and running!\n");
        watchdog->consecutive_failures = 0;
    }
}

// Handle a failed check
int handle_failure(watchdog_t* watchdog) {
    // Should we sound the alarm?
    if (watchdog->consecutive_failures >= watchdog->max_failures) {
        printf("Website has failed too many times! Time to alert the team!\n");
        
        // TODO: Implement your alert system here
        
        // Reset our consecutive failures
        watchdog->consecutive_failures = 0;
    }
}

// Start our monitoring loop
void start_monitoring(watchdog_t* watchdog) {
    while (1) {
        // Check the uptime
        check_uptime(watchdog);
        
        // Handle any failures
        handle_failure(watchdog);
        
        // Wait a bit before checking again
        sleep(watchdog->check_interval);
    }
}

// Main function: Where it all begins
int main() {
    // Our website watchdog
    watchdog_t watchdog = {
        .url = "https://www.myawesomewebsite.com",
        .last_checked = 0,
        .check_interval = 30, // Check every 30 seconds
        .consecutive_failures = 0,
        .max_failures = 3 // Tolerance for 3 failures
    };
    
    // Start our monitoring loop
    start_monitoring(&watchdog);
    
    return 0;
}