//GPT-4o-mini DATASET v1.0 Category: Building a IMAP Client ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <curl/curl.h>

#define IMAP_URL "imaps://imap.example.com"
#define EMAIL "your_email@example.com"
#define PASSWORD "your_password"

// Function to write the response received from IMAP server
size_t WriteCallback(void *contents, size_t size, size_t nmemb, void *userp) {
    ((char *)userp)[strlen(userp)] = '\0'; // Ensure null-terminated
    strcat(userp, contents);
    return size * nmemb;
}

// Function to list mailboxes
void list_mailboxes(CURL *curl) {
    CURLcode res;
    char response[8192] = ""; // Buffer to store the response

    curl_easy_setopt(curl, CURLOPT_URL, IMAP_URL);
    curl_easy_setopt(curl, CURLOPT_USERPWD, EMAIL ":" PASSWORD);
    curl_easy_setopt(curl, CURLOPT_CUSTOMREQUEST, "LIST \"\" \"*\"");
    curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, WriteCallback);
    curl_easy_setopt(curl, CURLOPT_WRITEDATA, response);
    curl_easy_setopt(curl, CURLOPT_VERBOSE, 1L);  // Enable verbose for debugging

    res = curl_easy_perform(curl);
    if(res != CURLE_OK) {
        fprintf(stderr, "curl_easy_perform() failed: %s\n", curl_easy_strerror(res));
    } else {
        printf("Mailboxes:\n%s\n", response);
    }
}

// The main program
int main() {
    CURL *curl;
    CURLcode res;

    // Initialize curl
    curl_global_init(CURL_GLOBAL_DEFAULT);
    curl = curl_easy_init();

    if(curl) {
        // Let's embark on the quest to list mailboxes
        printf("Connecting to IMAP server...\n");
        list_mailboxes(curl);

        // Cleanup CURL resources
        curl_easy_cleanup(curl);
    } else {
        fprintf(stderr, "Failed to initialize CURL.\n");
    }

    // Cleanup global CURL resources
    curl_global_cleanup();
    return 0;
}