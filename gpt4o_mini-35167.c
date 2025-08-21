//GPT-4o-mini DATASET v1.0 Category: Building a IMAP Client ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <curl/curl.h>

#define IMAP_SERVER "imap.example.com"  // Replace with your IMAP server
#define USERNAME "your_username"          // Replace with your IMAP username
#define PASSWORD "your_password"          // Replace with your IMAP password

// Callback function for curl to write data into a buffer
size_t write_callback(void *ptr, size_t size, size_t nmemb, void *data) {
    strcat(data, ptr);
    return size * nmemb;
}

void list_mailboxes(CURL *curl) {
    CURLcode res;
    char mailbox_list[4096] = ""; // Buffer to store mailbox list

    // Set up curl options for listing mailboxes
    curl_easy_setopt(curl, CURLOPT_URL, "imaps://" IMAP_SERVER);
    curl_easy_setopt(curl, CURLOPT_USERNAME, USERNAME);
    curl_easy_setopt(curl, CURLOPT_PASSWORD, PASSWORD);
    curl_easy_setopt(curl, CURLOPT_CUSTOMREQUEST, "A001 LIST \"\" \"*\"");
    curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, write_callback);
    curl_easy_setopt(curl, CURLOPT_WRITEDATA, mailbox_list);
    curl_easy_setopt(curl, CURLOPT_VERBOSE, 1L); // for debugging

    // Perform the request
    res = curl_easy_perform(curl);
    if (res != CURLE_OK) {
        fprintf(stderr, "curl_easy_perform() failed: %s\n", curl_easy_strerror(res));
    } else {
        printf("Mailbox List:\n%s\n", mailbox_list);
    }
}

void fetch_subjects(CURL *curl) {
    CURLcode res;
    char email_data[4096] = ""; // Buffer to store email data

    // Set up curl options for fetching subjects
    curl_easy_setopt(curl, CURLOPT_URL, "imaps://" IMAP_SERVER"/INBOX");
    curl_easy_setopt(curl, CURLOPT_CUSTOMREQUEST, "A002 SEARCH UNSEEN");
    curl_easy_setopt(curl, CURLOPT_USERNAME, USERNAME);
    curl_easy_setopt(curl, CURLOPT_PASSWORD, PASSWORD);
    curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, write_callback);
    curl_easy_setopt(curl, CURLOPT_WRITEDATA, email_data);
    
    // Perform the request
    res = curl_easy_perform(curl);
    if (res != CURLE_OK) {
        fprintf(stderr, "curl_easy_perform() failed: %s\n", curl_easy_strerror(res));
    } else {
        printf("Fetched Email Data:\n%s\n", email_data);
    }
}

int main(void) {
    CURL *curl;
    curl_global_init(CURL_GLOBAL_DEFAULT);
    curl = curl_easy_init();
    
    if(curl) {
        // List all mailboxes
        printf("Listing mailboxes...\n");
        list_mailboxes(curl);

        // Fetch subjects of unseen emails
        printf("Fetching subjects of unseen emails...\n");
        fetch_subjects(curl);

        // Clean up
        curl_easy_cleanup(curl);
    } else {
        printf("Failed to initialize CURL\n");
    }

    curl_global_cleanup();
    return 0;
}