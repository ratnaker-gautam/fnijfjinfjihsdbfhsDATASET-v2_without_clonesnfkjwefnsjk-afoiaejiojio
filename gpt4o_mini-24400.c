//GPT-4o-mini DATASET v1.0 Category: Building a IMAP Client ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <curl/curl.h>
#include <pthread.h>

#define MAX_THREADS 5
#define BUFFER_SIZE 1000

typedef struct {
    char* username;
    char* password;
} UserCredentials;

typedef struct {
    char* response;
    size_t size;
} ResponseData;

void* fetch_emails(void* arg) {
    UserCredentials* creds = (UserCredentials*)arg;
    CURL* curl;
    CURLcode res;

    ResponseData response_data = {NULL, 0};
    curl_global_init(CURL_GLOBAL_ALL);
    curl = curl_easy_init();

    if(curl) {
        // Set IMAP server URL
        char url[100];
        snprintf(url, sizeof(url), "imap://%s@imap.example.com/INBOX", creds->username);

        curl_easy_setopt(curl, CURLOPT_URL, url);
        curl_easy_setopt(curl, CURLOPT_USERNAME, creds->username);
        curl_easy_setopt(curl, CURLOPT_PASSWORD, creds->password);
        curl_easy_setopt(curl, CURLOPT_CUSTOMREQUEST, "FETCH 1:* (ENVELOPE)");
        
        // Function to capture response data
        curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, NULL);
        curl_easy_setopt(curl, CURLOPT_WRITEDATA, &response_data);

        // Perform the request
        res = curl_easy_perform(curl);

        if(res != CURLE_OK) {
            fprintf(stderr, "curl_easy_perform() failed: %s\n", curl_easy_strerror(res));
        } else {
            printf("Email Subjects for %s:\n%s\n", creds->username, response_data.response);  
        }
        
        // Cleanup
        curl_easy_cleanup(curl);
    }

    free(response_data.response);
    curl_global_cleanup();
    return NULL;
}

void start_imap_client(UserCredentials* creds, int thread_id) {
    pthread_t thread;
    if (pthread_create(&thread, NULL, fetch_emails, (void*)creds) != 0) {
        fprintf(stderr, "Error creating thread %d\n", thread_id);
        return;
    }
    pthread_join(thread, NULL);
}

int main() {
    UserCredentials users[MAX_THREADS] = {
        {"user1", "password1"},
        {"user2", "password2"},
        {"user3", "password3"},
        {"user4", "password4"},
        {"user5", "password5"}
    };

    // Start multiple threads to fetch emails
    for(int i = 0; i < MAX_THREADS; ++i) {
        printf("Starting thread for user: %s\n", users[i].username);
        start_imap_client(&users[i], i);
    }
    
    return 0;
}