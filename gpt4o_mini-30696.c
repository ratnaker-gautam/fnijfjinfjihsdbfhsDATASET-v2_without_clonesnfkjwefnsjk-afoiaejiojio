//GPT-4o-mini DATASET v1.0 Category: Building a IMAP Client ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <curl/curl.h>

#define SERVER "imap://imap.your-mail-provider.com/"
#define USERNAME "your_email@example.com"
#define PASSWORD "your_password"

typedef struct {
    char *ptr;
    size_t len;
} String;

void init_string(String *s) {
    s->len = 0;
    s->ptr = malloc(s->len + 1);
    if (s->ptr == NULL) {
        fprintf(stderr, "Failed to allocate memory\n");
        exit(EXIT_FAILURE);
    }
    s->ptr[0] = '\0';
}

size_t writecallback(void *ptr, size_t size, size_t nmemb, String *s) {
    size_t new_len = s->len + size * nmemb;
    s->ptr = realloc(s->ptr, new_len + 1);
    if (s->ptr == NULL) {
        fprintf(stderr, "Failed to reallocate memory\n");
        exit(EXIT_FAILURE);
    }
    memcpy(s->ptr + s->len, ptr, size * nmemb);
    s->ptr[new_len] = '\0';
    s->len = new_len;
    return size * nmemb;
}

void fetch_mailbox_list() {
    CURL *curl;
    CURLcode res;
    String response;

    init_string(&response);
    
    curl_global_init(CURL_GLOBAL_DEFAULT);
    
    curl = curl_easy_init();
    if(curl) {
        curl_easy_setopt(curl, CURLOPT_URL, SERVER "INBOX");
        curl_easy_setopt(curl, CURLOPT_USERNAME, USERNAME);
        curl_easy_setopt(curl, CURLOPT_PASSWORD, PASSWORD);
        curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, writecallback);
        curl_easy_setopt(curl, CURLOPT_WRITEDATA, &response);
        curl_easy_setopt(curl, CURLOPT_VERBOSE, 1L);
        
        // Perform the request
        res = curl_easy_perform(curl);
        
        // Check for errors
        if(res != CURLE_OK) {
            fprintf(stderr, "curl_easy_perform() failed: %s\n", curl_easy_strerror(res));
        } else {
            printf("Mailbox List:\n%s\n", response.ptr);
        }
        
        // Cleanup
        curl_easy_cleanup(curl);
    }
    
    free(response.ptr);
    curl_global_cleanup();
}

int main(void) {
    printf("Welcome to the simple IMAP client!\n");
    printf("Fetching mailbox list...\n");
    
    fetch_mailbox_list();
    
    printf("Done fetching mailbox list. Have a great day!\n");
    
    return 0;
}