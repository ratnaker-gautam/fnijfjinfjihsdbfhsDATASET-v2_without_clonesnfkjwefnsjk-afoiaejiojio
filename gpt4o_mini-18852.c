//GPT-4o-mini DATASET v1.0 Category: Building a IMAP Client ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <curl/curl.h>

#define MAX_LINE_LENGTH 1024

// Structure to hold the response
struct response_data {
    char *data;
    size_t length;
};

// Callback function to handle data received from the server
size_t write_callback(void *ptr, size_t size, size_t nmemb, struct response_data *data) {
    size_t total_size = size * nmemb;
    data->data = realloc(data->data, data->length + total_size + 1);
    if(data->data == NULL) {
        fprintf(stderr, "Failed to allocate memory\n");
        return 0;
    }
    
    memcpy(data->data + data->length, ptr, total_size);
    data->length += total_size;
    data->data[data->length] = '\0'; // Null-terminate the string
    return total_size;
}

// Function to list mail folders
void list_folders(CURL *curl, const char *url) {
    struct response_data response = {NULL, 0};
    curl_easy_setopt(curl, CURLOPT_URL, url);
    curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, write_callback);
    curl_easy_setopt(curl, CURLOPT_WRITEDATA, &response);
    curl_easy_setopt(curl, CURLOPT_CUSTOMREQUEST, "LIST \"\" *");

    CURLcode res = curl_easy_perform(curl);
    if(res != CURLE_OK) {
        fprintf(stderr, "curl_easy_perform() failed: %s\n", curl_easy_strerror(res));
    } else {
        printf("Folders:\n%s\n", response.data);
    }
    free(response.data);
}

// Function to fetch mails from a specific folder
void fetch_mails(CURL *curl, const char *url, const char *folder) {
    struct response_data response = {NULL, 0};

    char fetch_url[MAX_LINE_LENGTH];
    snprintf(fetch_url, sizeof(fetch_url), "%s/%s", url, folder);
    
    curl_easy_setopt(curl, CURLOPT_URL, fetch_url);
    curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, write_callback);
    curl_easy_setopt(curl, CURLOPT_WRITEDATA, &response);
    curl_easy_setopt(curl, CURLOPT_CUSTOMREQUEST, "FETCH 1:* BODY[]");

    CURLcode res = curl_easy_perform(curl);
    if(res != CURLE_OK) {
        fprintf(stderr, "curl_easy_perform() failed: %s\n", curl_easy_strerror(res));
    } else {
        printf("Emails in '%s':\n%s\n", folder, response.data);
    }
    free(response.data);
}

int main() {
    // Initialize CURL
    curl_global_init(CURL_GLOBAL_ALL);
    CURL *curl = curl_easy_init();
    if(curl) {
        const char *username = "your_email@example.com";
        const char *password = "your_password";
        const char *server = "imap.example.com";
        const char *url = "imap://%3A/";
        
        // Set authentication
        char user_url[MAX_LINE_LENGTH];
        snprintf(user_url, sizeof(user_url), "%s%s:password@%s", url, username, server);
        
        curl_easy_setopt(curl, CURLOPT_USERNAME, username);
        curl_easy_setopt(curl, CURLOPT_PASSWORD, password);
        
        // List folders
        list_folders(curl, user_url);
        
        // Fetch mails from inbox
        fetch_mails(curl, user_url, "INBOX");
        
        // Cleanup
        curl_easy_cleanup(curl);
    }
    
    // Cleanup global CURL resources
    curl_global_cleanup();
    return 0;
}