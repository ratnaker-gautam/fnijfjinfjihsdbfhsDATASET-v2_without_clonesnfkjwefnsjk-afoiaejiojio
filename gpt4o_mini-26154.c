//GPT-4o-mini DATASET v1.0 Category: Building a IMAP Client ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <curl/curl.h>

#define EMAIL "your_email@example.com"
#define PASSWORD "your_password"
#define IMAP_URL "imaps://imap.example.com:993"

// Function to handle the response from the server
size_t write_callback(void *content, size_t size, size_t nmemb, void *userp) {
    size_t total_size = size * nmemb;
    printf("%.*s", (int)total_size, (char *)content);
    return total_size;
}

// Function to connect to the IMAP server and perform the operations
void fetch_emails(CURL *curl) {
    CURLcode res;

    // SETUP IMAP LOGIN
    curl_easy_setopt(curl, CURLOPT_USERNAME, EMAIL);
    curl_easy_setopt(curl, CURLOPT_PASSWORD, PASSWORD);
    
    // Set the URL
    curl_easy_setopt(curl, CURLOPT_URL, IMAP_URL "/INBOX");

    // Set up the write callback to handle the response
    curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, write_callback);

    // Perform the request to list emails in the inbox
    res = curl_easy_perform(curl);
    if (res != CURLE_OK) {
        fprintf(stderr, "curl_easy_perform() failed: %s\n", curl_easy_strerror(res));
    }
}

int main(void) {
    CURL *curl;
    CURLcode res;

    // Initialize the curl library
    curl_global_init(CURL_GLOBAL_DEFAULT);
    curl = curl_easy_init();
    if(curl) {
        // Enable debugging
        curl_easy_setopt(curl, CURLOPT_VERBOSE, 1L);

        // Set the server and username/password
        fetch_emails(curl);

        // Clean up
        curl_easy_cleanup(curl);
    }

    // Clean up the curl library
    curl_global_cleanup();
    return 0;
}