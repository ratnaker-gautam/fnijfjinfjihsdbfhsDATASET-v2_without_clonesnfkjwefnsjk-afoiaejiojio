//GPT-4o-mini DATASET v1.0 Category: Building a IMAP Client ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <curl/curl.h>
#include <openssl/ssl.h>

// Structure to hold email data
struct email {
    char *message;
    size_t size;
};

// Callback function to write fetched email data to email structure
size_t write_callback(void *ptr, size_t size, size_t nmemb, struct email *data) {
    size_t total_size = size * nmemb;

    // Resize buffer for new message
    data->message = realloc(data->message, data->size + total_size + 1);
    if(data->message == NULL) {
        printf("Failed to allocate memory.\n");
        return 0; // Return 0 to signal error to curl
    }

    // Copy the fetched data to the email structure
    memcpy(&(data->message[data->size]), ptr, total_size);
    data->size += total_size;
    data->message[data->size] = 0; // Null-terminate the string

    return total_size;
}

// Function to list mailboxes
void list_mailboxes(CURL *curl) {
    CURLcode res;
    struct email mailbox_list = {NULL, 0};

    curl_easy_setopt(curl, CURLOPT_URL, "imaps://imap.example.com/"); // Change to your IMAP server
    curl_easy_setopt(curl, CURLOPT_CUSTOMREQUEST, "LIST \"\" \"*\"");
    curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, write_callback);
    curl_easy_setopt(curl, CURLOPT_WRITEDATA, &mailbox_list);
    curl_easy_setopt(curl, CURLOPT_USERNAME, "your_username"); // Set your username
    curl_easy_setopt(curl, CURLOPT_PASSWORD, "your_password"); // Set your password
    curl_easy_setopt(curl, CURLOPT_USE_SSL, CURLUSESSL_ALL);

    res = curl_easy_perform(curl);
    if (res != CURLE_OK) {
        fprintf(stderr, "curl_easy_perform() failed: %s\n", curl_easy_strerror(res));
    } else {
        printf("Mailboxes:\n%s\n", mailbox_list.message);
    }

    free(mailbox_list.message);
}

// Function to fetch an email
void fetch_email(CURL *curl, const char *email_number) {
    CURLcode res;
    struct email received_email = {NULL, 0};
    char url[256];

    snprintf(url, sizeof(url), "imaps://imap.example.com/INBOX;%s", email_number); // Change to your IMAP server

    curl_easy_setopt(curl, CURLOPT_URL, url);
    curl_easy_setopt(curl, CURLOPT_CUSTOMREQUEST, "FETCH");
    curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, write_callback);
    curl_easy_setopt(curl, CURLOPT_WRITEDATA, &received_email);
    curl_easy_setopt(curl, CURLOPT_USERNAME, "your_username"); // Set your username
    curl_easy_setopt(curl, CURLOPT_PASSWORD, "your_password"); // Set your password
    curl_easy_setopt(curl, CURLOPT_USE_SSL, CURLUSESSL_ALL);

    res = curl_easy_perform(curl);
    if (res != CURLE_OK) {
        fprintf(stderr, "curl_easy_perform() failed: %s\n", curl_easy_strerror(res));
    } else {
        printf("Fetched Email #%s:\n%s\n", email_number, received_email.message);
    }

    free(received_email.message);
}

int main(void) {
    CURL *curl;
    CURLcode res;

    // Initialize the CURL library
    curl_global_init(CURL_GLOBAL_DEFAULT);
    curl = curl_easy_init();
    
    if (curl) {
        // List mailboxes
        list_mailboxes(curl);
        
        // Fetch email (replace "1" with the desired email number)
        fetch_email(curl, "1");
        
        // Clean up
        curl_easy_cleanup(curl);
    } else {
        fprintf(stderr, "Failed to initialize CURL.\n");
    }

    // Clean up CURL global resources
    curl_global_cleanup();

    return 0;
}