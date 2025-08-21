//GPT-4o-mini DATASET v1.0 Category: Building a IMAP Client ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <curl/curl.h>

#define SERVER "imap.example.com"  // Replace with your IMAP server
#define USERNAME "your_email@example.com"  // Your email address
#define PASSWORD "your_password"  // Your email password
#define FOLDER "INBOX"

struct curl_slist *headers = NULL;

static size_t write_callback(void *ptr, size_t size, size_t nmemb, void *userdata) {
    printf("%.*s", (int)(size * nmemb), (char *)ptr);
    return size * nmemb;
}

void list_mail_folders(CURL *curl) {
    CURLcode res;
    curl_easy_setopt(curl, CURLOPT_URL, SERVER "/");  // Base URL for IMAP connection
    curl_easy_setopt(curl, CURLOPT_USERPWD, USERNAME ":" PASSWORD);
    curl_easy_setopt(curl, CURLOPT_HTTPAUTH, CURLAUTH_BASIC);
    curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, write_callback);
    
    // Send command to list mail folders
    headers = curl_slist_append(headers, "MAILBOX INBOX");
    curl_easy_setopt(curl, CURLOPT_HTTPHEADER, headers);

    res = curl_easy_perform(curl);
    if (res != CURLE_OK) {
        fprintf(stderr, "curl_easy_perform() failed: %s\n", curl_easy_strerror(res));
    }
    curl_slist_free_all(headers);
}

void fetch_email_headers(CURL *curl) {
    CURLcode res;
    curl_easy_setopt(curl, CURLOPT_URL, SERVER "/INBOX/;msgnum=1");  // Change msgnum for more emails
    curl_easy_setopt(curl, CURLOPT_USERPWD, USERNAME ":" PASSWORD);
    curl_easy_setopt(curl, CURLOPT_HTTPAUTH, CURLAUTH_BASIC);
    curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, write_callback);
    
    // Send command to fetch email headers
    headers = curl_slist_append(headers, "FETCH 1 BODY[HEADER]");
    curl_easy_setopt(curl, CURLOPT_HTTPHEADER, headers);

    res = curl_easy_perform(curl);
    if (res != CURLE_OK) {
        fprintf(stderr, "curl_easy_perform() failed: %s\n", curl_easy_strerror(res));
    }
    curl_slist_free_all(headers);
}

int main(void) {
    CURL *curl;
    CURLcode res;

    // Initialize the CURL library
    curl_global_init(CURL_GLOBAL_DEFAULT);
    
    // Initialize a CURL session
    curl = curl_easy_init();
    if(curl) {
        // Show program intention
        printf("Connecting to IMAP server: %s\n", SERVER);
        
        // List mail folders
        list_mail_folders(curl);
        
        // Fetch email headers
        fetch_email_headers(curl);
        
        // Cleanup CURL session
        curl_easy_cleanup(curl);
    }

    // Cleanup the CURL library
    curl_global_cleanup();
    return 0;
}