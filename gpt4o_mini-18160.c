//GPT-4o-mini DATASET v1.0 Category: Building a IMAP Client ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <curl/curl.h>

#define BUFFER_SIZE 256

// Function to write the response data to a buffer
size_t write_callback(void *ptr, size_t size, size_t nmemb, void *data) {
    strncat((char *)data, ptr, size * nmemb);
    return size * nmemb;
}

// Function to fetch the mailboxes from the server
void list_mailboxes(const char *url, const char *user, const char *password) {
    CURL *curl;
    CURLcode res;
    char response[BUFFER_SIZE * 10] = {0}; // Large enough for response

    curl_global_init(CURL_GLOBAL_DEFAULT);
    curl = curl_easy_init();
    if(curl) {
        curl_easy_setopt(curl, CURLOPT_URL, url);
        curl_easy_setopt(curl, CURLOPT_USERPWD, user);
        curl_easy_setopt(curl, CURLOPT_PASSWORD, password);
        curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, write_callback);
        curl_easy_setopt(curl, CURLOPT_WRITEDATA, response);

        // Fetch mailboxes
        curl_easy_setopt(curl, CURLOPT_CUSTOMREQUEST, "LIST \"\" \"*\"");
        res = curl_easy_perform(curl);

        if(res != CURLE_OK) {
            fprintf(stderr, "curl_easy_perform() failed: %s\n", curl_easy_strerror(res));
        } else {
            printf("Mailboxes:\n%s\n", response);
        }
        curl_easy_cleanup(curl);
    }
    curl_global_cleanup();
}

// Function to fetch email subjects from a mailbox
void fetch_email_subjects(const char *url, const char *user, const char *password, const char *mailbox) {
    CURL *curl;
    CURLcode res;
    char response[BUFFER_SIZE * 10] = {0};

    curl_global_init(CURL_GLOBAL_DEFAULT);
    curl = curl_easy_init();
    if(curl) {
        char request[BUFFER_SIZE];
        snprintf(request, sizeof(request), "SELECT \"%s\"", mailbox);

        curl_easy_setopt(curl, CURLOPT_URL, url);
        curl_easy_setopt(curl, CURLOPT_USERPWD, user);
        curl_easy_setopt(curl, CURLOPT_PASSWORD, password);
        curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, write_callback);
        curl_easy_setopt(curl, CURLOPT_WRITEDATA, response);

        // Fetch email subjects
        curl_easy_setopt(curl, CURLOPT_CUSTOMREQUEST, request);
        res = curl_easy_perform(curl);
        
        if(res != CURLE_OK) {
            fprintf(stderr, "curl_easy_perform() failed: %s\n", curl_easy_strerror(res));
        } else {
            printf("Email Subjects in '%s':\n%s\n", mailbox, response);
        }

        curl_easy_cleanup(curl);
    }
    curl_global_cleanup();
}

int main(int argc, char **argv) {
    if(argc < 5) {
        fprintf(stderr, "Usage: %s <imap_server> <username> <password> <mailbox>\n", argv[0]);
        return 1;
    }

    const char *imap_server = argv[1];
    const char *username = argv[2];
    const char *password = argv[3];
    const char *mailbox = argv[4];

    // Construct the URL
    char url[BUFFER_SIZE];
    snprintf(url, sizeof(url), "imaps://%s", imap_server);

    list_mailboxes(url, username, password);
    fetch_email_subjects(url, username, password, mailbox);

    return 0;
}