//GPT-4o-mini DATASET v1.0 Category: Building a IMAP Client ; Style: enthusiastic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <curl/curl.h>

#define MAX_EMAILS 100
#define EMAIL_SUBJECT_LENGTH 256

// Struct to store information about the emails
typedef struct {
    char subjects[MAX_EMAILS][EMAIL_SUBJECT_LENGTH];
    int count;
} EmailList;

// Callback function to handle the received email data
size_t write_callback(void *ptr, size_t size, size_t nmemb, void *userdata) {
    EmailList *emailList = (EmailList *)userdata;
    const char *data = (const char *)ptr;
    
    // Process the email subject (this is just a simplification)
    if (emailList->count < MAX_EMAILS) {
        sscanf(data, "Subject: %[^\r\n]", emailList->subjects[emailList->count]);
        emailList->count++;
    }
    
    return size * nmemb;
}

// Initialize and get the inbox emails
void retrieve_inbox(const char *username, const char *password, const char *imap_url) {
    CURL *curl;
    CURLcode res;
    EmailList emailList;
    emailList.count = 0;

    // Initialize CURL
    curl_global_init(CURL_GLOBAL_DEFAULT);
    curl = curl_easy_init();
    
    if (curl) {
        // Set the URL for the INBOX
        curl_easy_setopt(curl, CURLOPT_URL, imap_url);
        
        // Set the username and password for authentication
        curl_easy_setopt(curl, CURLOPT_USERNAME, username);
        curl_easy_setopt(curl, CURLOPT_PASSWORD, password);
        
        // Set the callback for data received
        curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, write_callback);
        curl_easy_setopt(curl, CURLOPT_WRITEDATA, (void *)&emailList);
        
        // Establish the connection and retrieve the emails from the inbox
        res = curl_easy_perform(curl);
        
        // Check for errors
        if (res != CURLE_OK) {
            fprintf(stderr, "curl_easy_perform() failed: %s\n", curl_easy_strerror(res));
        } else {
            printf("Successfully retrieved %d emails:\n", emailList.count);
            for (int i = 0; i < emailList.count; i++) {
                printf("Email %d Subject: %s\n", i + 1, emailList.subjects[i]);
            }
        }
        
        // Cleanup
        curl_easy_cleanup(curl);
    } else {
        fprintf(stderr, "Failed to initialize curl!\n");
    }
    
    curl_global_cleanup();
}

int main(int argc, char *argv[]) {
    if (argc != 4) {
        fprintf(stderr, "Usage: %s <username> <password> <imap_url>\n", argv[0]);
        return EXIT_FAILURE;
    }
    
    const char *username = argv[1];
    const char *password = argv[2];
    const char *imap_url = argv[3];

    printf("🚀 Welcome to the IMAP Client! 🚀\n");
    printf("Logging in with username: %s ...\n", username);
    
    retrieve_inbox(username, password, imap_url);

    printf("🎉 Thank you for using the IMAP Client! 🎉\n");

    return EXIT_SUCCESS;
}