//GPT-4o-mini DATASET v1.0 Category: Building a IMAP Client ; Style: lively
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <curl/curl.h>

#define MAX_EMAIL_LENGTH 256
#define MAX_PASSWORD_LENGTH 256
#define BUFFER_SIZE 4096

typedef struct {
    char *ptr;
    size_t len;
} MemoryBlock;

// Function to initialize memory block for received data
static size_t WriteMemoryCallback(void *contents, size_t size, size_t nmemb, MemoryBlock *mem) {
    size_t realsize = size * nmemb;
    mem->ptr = realloc(mem->ptr, mem->len + realsize + 1);
    if (mem->ptr == NULL) {
        printf("Not enough memory!");
        return 0;
    }
    memcpy(&(mem->ptr[mem->len]), contents, realsize);
    mem->len += realsize;
    mem->ptr[mem->len] = 0;
    return realsize;
}

// Function to display the mailbox list
void displayMailboxes(CURL *curl, const char *username, const char *password) {
    CURLcode res;
    MemoryBlock mem;
    mem.ptr = malloc(1);
    mem.len = 0;

    char url[MAX_EMAIL_LENGTH + 20];
    snprintf(url, sizeof(url), "imaps://imap.example.com/"); // Change to your IMAP server address

    curl_easy_setopt(curl, CURLOPT_URL, url);
    curl_easy_setopt(curl, CURLOPT_USERNAME, username);
    curl_easy_setopt(curl, CURLOPT_PASSWORD, password);
    curl_easy_setopt(curl, CURLOPT_USE_SSL, CURLUSESSL_ALL);
    curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, WriteMemoryCallback);
    curl_easy_setopt(curl, CURLOPT_WRITEDATA, (void *)&mem);
    curl_easy_setopt(curl, CURLOPT_CUSTOMREQUEST, "LIST");

    res = curl_easy_perform(curl);

    if (res != CURLE_OK) {
        fprintf(stderr, "curl_easy_perform() failed: %s\n", curl_easy_strerror(res));
    } else {
        printf("Mailboxes:\n%s\n", mem.ptr);
    }

    free(mem.ptr);
}

// Function to fetch emails from a mailbox
void fetchEmails(CURL *curl, const char *username, const char *password, const char *mailbox) {
    CURLcode res;
    MemoryBlock mem;
    mem.ptr = malloc(1);
    mem.len = 0;

    char url[MAX_EMAIL_LENGTH + 50];
    snprintf(url, sizeof(url), "imaps://imap.example.com/%s", mailbox);

    curl_easy_setopt(curl, CURLOPT_URL, url);
    curl_easy_setopt(curl, CURLOPT_USERNAME, username);
    curl_easy_setopt(curl, CURLOPT_PASSWORD, password);
    curl_easy_setopt(curl, CURLOPT_USE_SSL, CURLUSESSL_ALL);
    curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, WriteMemoryCallback);
    curl_easy_setopt(curl, CURLOPT_WRITEDATA, (void *)&mem);
    curl_easy_setopt(curl, CURLOPT_CUSTOMREQUEST, "FETCH 1:* (RFC822)");

    res = curl_easy_perform(curl);

    if (res != CURLE_OK) {
        fprintf(stderr, "curl_easy_perform() failed: %s\n", curl_easy_strerror(res));
    } else {
        printf("Emails in mailbox '%s':\n%s\n", mailbox, mem.ptr);
    }

    free(mem.ptr);
}

int main(void) {
    CURL *curl;
    char username[MAX_EMAIL_LENGTH];
    char password[MAX_PASSWORD_LENGTH];

    curl_global_init(CURL_GLOBAL_ALL);
    curl = curl_easy_init();
    if (!curl) {
        fprintf(stderr, "Failed to initialize curl\n");
        return 1;
    }

    printf("Welcome to Basic IMAP Client!\n");
    printf("Enter your email address: ");
    fgets(username, sizeof(username), stdin);
    username[strcspn(username, "\n")] = 0; // Remove newline

    printf("Enter your password: ");
    fgets(password, sizeof(password), stdin);
    password[strcspn(password, "\n")] = 0; // Remove newline

    displayMailboxes(curl, username, password);

    char mailbox[MAX_EMAIL_LENGTH];
    printf("Enter the mailbox name you want to fetch emails from: ");
    fgets(mailbox, sizeof(mailbox), stdin);
    mailbox[strcspn(mailbox, "\n")] = 0; // Remove newline

    fetchEmails(curl, username, password, mailbox);

    curl_easy_cleanup(curl);
    curl_global_cleanup();

    return 0;
}