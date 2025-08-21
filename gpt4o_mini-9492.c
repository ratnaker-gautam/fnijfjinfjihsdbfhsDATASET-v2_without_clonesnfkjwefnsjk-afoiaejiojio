//GPT-4o-mini DATASET v1.0 Category: Building a IMAP Client ; Style: recursive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <curl/curl.h>

#define MAX_EMAILS 100

// Structure to hold email data
typedef struct {
    char *email[MAX_EMAILS];
    int count;
} EmailList;

// Callback function to handle the fetched emails
size_t write_callback(void *ptr, size_t size, size_t nmemb, EmailList *emails) {
    size_t total_size = size * nmemb;
    
    if (emails->count < MAX_EMAILS) {
        emails->email[emails->count] = malloc(total_size + 1);
        if (emails->email[emails->count] == NULL) {
            fprintf(stderr, "Memory allocation failed\n");
            return 0;
        }
        memcpy(emails->email[emails->count], ptr, total_size);
        emails->email[emails->count][total_size] = '\0';
        emails->count++;
    }
    
    return total_size;
}

// Recursive function to fetch emails
int fetch_emails(CURL *curl, EmailList *emails) {
    CURLcode res = curl_easy_perform(curl);
    
    if (res != CURLE_OK) {
        fprintf(stderr, "curl_easy_perform() failed: %s\n", curl_easy_strerror(res));
        return -1;
    }
    
    // Print fetched emails
    for (int i = 0; i < emails->count; i++) {
        printf("Email %d: %s\n", i + 1, emails->email[i]);
        free(emails->email[i]); // Freeing the allocated memory
    }

    // Check if there are more emails to fetch
    if (emails->count < MAX_EMAILS) {
        return fetch_emails(curl, emails); // Recursive call
    }

    return 0;
}

// Main function to set up CURL and invoke email fetching
int main(void) {
    CURL *curl;
    CURLcode res;
    EmailList emails = { .count = 0 };
    
    curl_global_init(CURL_GLOBAL_ALL);
    curl = curl_easy_init();
    
    if(curl) {
        // Set the URL of the IMAP server
        curl_easy_setopt(curl, CURLOPT_URL, "imaps://imap.example.com/INBOX");

        // Set the callback to handle the fetched data
        curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, write_callback);
        curl_easy_setopt(curl, CURLOPT_WRITEDATA, &emails);
        
        // Set user credentials
        curl_easy_setopt(curl, CURLOPT_USERPWD, "username:password");

        // Enable SSL
        curl_easy_setopt(curl, CURLOPT_USE_SSL, CURLUSESSL_ALL);
        
        // Perform the fetch and recurse to get all emails
        int result = fetch_emails(curl, &emails);
        if (result == -1) {
            fprintf(stderr, "Failed to fetch emails.\n");
        }

        // Clean up
        curl_easy_cleanup(curl);
    } else {
        fprintf(stderr, "curl_easy_init() failed.\n");
    }

    curl_global_cleanup();
    return 0;
}