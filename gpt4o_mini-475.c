//GPT-4o-mini DATASET v1.0 Category: Browser Plugin ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include <curl/curl.h>

// Define the structure for holding plugin information
typedef struct {
    const char *name;
    const char *description;
    const char *version;
} plugin_info;

// Function to fetch the page content from a given URL
size_t write_callback(void *contents, size_t size, size_t nmemb, void *userp) {
    size_t total_size = size * nmemb;
    char *response = (char *)userp;

    // Append the new data to the response buffer
    strncat(response, contents, total_size);
    return total_size;
}

// Function to make a GET request to a specified URL
bool fetch_url(const char *url, char *response, size_t response_size) {
    CURL *curl;
    CURLcode res;

    // Initialize CURL
    curl = curl_easy_init();
    if (curl) {
        // Set the URL for the CURL request
        curl_easy_setopt(curl, CURLOPT_URL, url);
        // Set the write callback function
        curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, write_callback);
        // Set the response variable to capture the output
        curl_easy_setopt(curl, CURLOPT_WRITEDATA, response);
        
        // Perform the request
        res = curl_easy_perform(curl);
        // Check for errors
        if (res != CURLE_OK) {
            fprintf(stderr, "curl_easy_perform() failed: %s\n", curl_easy_strerror(res));
            curl_easy_cleanup(curl);
            return false;
        }
        
        // Clean up
        curl_easy_cleanup(curl);
        return true;
    }
    return false;
}

// Function to display plugin information
void print_plugin_info(plugin_info info) {
    printf("Plugin Name: %s\n", info.name);
    printf("Description: %s\n", info.description);
    printf("Version: %s\n\n", info.version);
}

// Entry point for the plugin
int main(int argc, char *argv[]) {
    plugin_info my_plugin = {
        "Simple Web Fetcher",
        "A simple browser plugin that fetches the content of a webpage.",
        "1.0"
    };

    // Display plugin information
    print_plugin_info(my_plugin);

    // Check if a URL was provided
    if (argc < 2) {
        fprintf(stderr, "Usage: %s <URL>\n", argv[0]);
        return EXIT_FAILURE;
    }

    // Prepare to fetch the provided URL
    char response[8192] = {0}; // Buffer for the HTTP response
    const char *url = argv[1];

    // Make the GET request
    if (fetch_url(url, response, sizeof(response))) {
        printf("Fetched content from %s:\n", url);
        printf("%s\n", response);
    } else {
        fprintf(stderr, "Failed to fetch content from %s.\n", url);
        return EXIT_FAILURE;
    }

    return EXIT_SUCCESS;
}