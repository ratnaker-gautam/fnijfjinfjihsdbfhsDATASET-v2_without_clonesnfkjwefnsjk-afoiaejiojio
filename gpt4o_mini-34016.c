//GPT-4o-mini DATASET v1.0 Category: Building a IMAP Client ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <curl/curl.h>

// Function to fetch and print mailbox list from IMAP server
size_t mailbox_list_callback(void *ptr, size_t size, size_t nmemb, void *userdata) {
    // Combining the data size into one size_t value
    size_t realsize = size * nmemb;
    // Print the mailbox data received from the server
    printf("%s", (char *)ptr);
    return realsize;
}

int main(int argc, char *argv[]) {
    // Check for the correct number of arguments
    if (argc != 4) {
        fprintf(stderr, "Usage: %s <IMAP_URL> <USERNAME> <PASSWORD>\n", argv[0]);
        return EXIT_FAILURE;
    }

    // Extract command line arguments
    const char *imap_url = argv[1];
    const char *username = argv[2];
    const char *password = argv[3];

    // Initialize CURL
    CURL *curl;
    CURLcode res;

    curl_global_init(CURL_GLOBAL_DEFAULT);
    curl = curl_easy_init();

    if(curl) {
        // Set the URL for the IMAP server
        curl_easy_setopt(curl, CURLOPT_URL, imap_url);
        // Enable the debug function to display the header
        curl_easy_setopt(curl, CURLOPT_VERBOSE, 1L);
        // Provide user authentication
        curl_easy_setopt(curl, CURLOPT_USERNAME, username);
        curl_easy_setopt(curl, CURLOPT_PASSWORD, password);
        // Set the callback function to capture mailbox list
        curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, mailbox_list_callback);
        // Set the command to list mailboxes
        curl_easy_setopt(curl, CURLOPT_CUSTOMREQUEST, "LIST \"\" \"*\"");

        // Perform the request, res will get the return code
        res = curl_easy_perform(curl);
        // Check for errors
        if(res != CURLE_OK) {
            fprintf(stderr, "curl_easy_perform() failed: %s\n", curl_easy_strerror(res));
        }

        // Cleanup
        curl_easy_cleanup(curl);
    }

    // Global cleanup for CURL
    curl_global_cleanup();

    return EXIT_SUCCESS;
}