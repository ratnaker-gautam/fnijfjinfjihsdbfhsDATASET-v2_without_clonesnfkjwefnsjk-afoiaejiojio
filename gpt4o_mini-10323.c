//GPT-4o-mini DATASET v1.0 Category: Building a IMAP Client ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <curl/curl.h>

#define MAX_EMAILS 5
#define SERVER "imaps://imap.example.com/"
#define USERNAME "your_email@example.com"
#define PASSWORD "your_password"
#define MAILBOX "INBOX"

struct email {
    char *subject;
    struct email *next;
};

static struct email *email_list = NULL;

size_t email_fetch_callback(void *ptr, size_t size, size_t nmemb, void *data) {
    char *response = (char *)ptr;
    char *subject = strstr(response, "Subject: ");
    if (subject) {
        subject += 9; // Skip "Subject: "
        char *end = strchr(subject, '\n'); // Find end of subject line
        if (end) *end = '\0'; // Null terminate the subject
        struct email *new_email = malloc(sizeof(struct email));
        if (new_email) {
            new_email->subject = strdup(subject);
            new_email->next = email_list;
            email_list = new_email;
        }
    }
    return size * nmemb;
}

void free_emails() {
    while (email_list) {
        struct email *temp = email_list;
        email_list = email_list->next;
        free(temp->subject);
        free(temp);
    }
}

void fetch_mailbox_emails(CURL *curl) {
    CURLcode res;

    curl_easy_setopt(curl, CURLOPT_URL, SERVER MAILBOX);
    curl_easy_setopt(curl, CURLOPT_USERNAME, USERNAME);
    curl_easy_setopt(curl, CURLOPT_PASSWORD, PASSWORD);
    curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, email_fetch_callback);

    res = curl_easy_perform(curl);
    if (res != CURLE_OK) {
        fprintf(stderr, "curl_easy_perform() failed: %s\n", curl_easy_strerror(res));
    }
}

void print_emails() {
    struct email *current = email_list;
    int count = 0;
    while (current && count < MAX_EMAILS) {
        printf("Email %d Subject: %s\n", count + 1, current->subject);
        current = current->next;
        count++;
    }
}

int main() {
    CURL *curl;
    CURLcode res;

    curl_global_init(CURL_GLOBAL_DEFAULT);
    curl = curl_easy_init();
    if (curl) {
        fetch_mailbox_emails(curl);
        print_emails();
        curl_easy_cleanup(curl);
    }

    free_emails();
    curl_global_cleanup();

    return 0;
}