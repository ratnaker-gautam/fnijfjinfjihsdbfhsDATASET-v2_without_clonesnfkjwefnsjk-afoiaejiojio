//GPT-4o-mini DATASET v1.0 Category: Building a IMAP Client ; Style: curious
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <curl/curl.h>

#define MAX_MAILBOXES 100
#define BUFFER_SIZE 4096

// This structure handles the responses from the IMAP server
struct string {
    char *ptr;
    size_t len;
};

// Initialize the string to an empty state
void init_string(struct string *s) {
    s->len = 0;
    s->ptr = malloc(s->len + 1);
    if (s->ptr == NULL) {
        fprintf(stderr, "Failed to allocate memory.\n");
        exit(EXIT_FAILURE);
    }
    s->ptr[0] = '\0';
}

// Callback function to handle the data received from the server
size_t write_callback(void *ptr, size_t size, size_t nmemb, struct string *s) {
    size_t realsize = size * nmemb;
    s->ptr = realloc(s->ptr, s->len + realsize + 1);
    if (s->ptr == NULL) {
        fprintf(stderr, "Failed to allocate memory during write_callback.\n");
        return 0;
    }
    memcpy(s->ptr + s->len, ptr, realsize);
    s->len += realsize;
    s->ptr[s->len] = '\0';
    return realsize;
}

// Function to connect to the IMAP server and list the mailboxes
void list_mailboxes(const char *user, const char *password, const char *server) {
    CURL *curl;
    CURLcode res;
    struct string response;
    
    init_string(&response);
    curl = curl_easy_init();
    if(curl) {
        // Create the URL for the mailbox listing
        char url[256];
        snprintf(url, sizeof(url), "imap://%s:993", server);
        
        curl_easy_setopt(curl, CURLOPT_URL, url);
        curl_easy_setopt(curl, CURLOPT_USERPWD, user);
        curl_easy_setopt(curl, CURLOPT_PASSWORD, password);
        curl_easy_setopt(curl, CURLOPT_USE_SSL, CURLUSESSL_ALL);
        curl_easy_setopt(curl, CURLOPT_CUSTOMREQUEST, "LIST \"\" \"*\"");
        curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, write_callback);
        curl_easy_setopt(curl, CURLOPT_WRITEDATA, &response);
        
        res = curl_easy_perform(curl);
        if(res != CURLE_OK) {
            fprintf(stderr, "curl_easy_perform() failed: %s\n", curl_easy_strerror(res));
        } else {
            printf("Mailboxes:\n%s\n", response.ptr);
        }
        
        // Cleanup
        curl_easy_cleanup(curl);
    }
    free(response.ptr);
}

int main() {
    char username[100];
    char password[100];
    char server[100];
    
    // Say hello to our curious user
    printf("Welcome to the Curious IMAP Client!\n");
    
    // Gather user information
    printf("Enter your IMAP server (e.g. imap.gmail.com): ");
    fgets(server, sizeof(server), stdin);
    strtok(server, "\n"); // Remove newline character

    printf("Enter your username: ");
    fgets(username, sizeof(username), stdin);
    strtok(username, "\n"); // Remove newline character
    
    printf("Enter your password: ");
    fgets(password, sizeof(password), stdin);
    strtok(password, "\n"); // Remove newline character
    
    // Now, let us venture forth and retrieve those mailboxes
    list_mailboxes(username, password, server);
    
    printf("Thank you for using the Curious IMAP Client!\n");
    return 0;
}