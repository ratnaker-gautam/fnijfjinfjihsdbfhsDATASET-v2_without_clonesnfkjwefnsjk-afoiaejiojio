//Falcon-180B DATASET v1.0 Category: Email Client ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>
#include <curl/curl.h>

#define MAX_SUBJECT_LENGTH 100
#define MAX_BODY_LENGTH 10000

typedef struct {
    char* subject;
    char* body;
    time_t timestamp;
} Email;

Email* create_email(char* subject, char* body) {
    Email* email = malloc(sizeof(Email));
    email->subject = strdup(subject);
    email->body = strdup(body);
    email->timestamp = time(NULL);
    return email;
}

void print_email(Email* email) {
    printf("Subject: %s\n", email->subject);
    printf("Body:\n%s\n", email->body);
    printf("Timestamp: %s\n", ctime(&email->timestamp));
}

void free_email(Email* email) {
    free(email->subject);
    free(email->body);
    free(email);
}

size_t WriteCallback(void* contents, size_t size, size_t nmemb, void* userp) {
    ((Email*)userp)->body = realloc(((Email*)userp)->body, strlen(((Email*)userp)->body) + size * nmemb + 1);
    strncat(((Email*)userp)->body, (char*)contents, size * nmemb);
    return size * nmemb;
}

Email* fetch_email(char* email_url) {
    CURL* curl;
    CURLcode res;
    Email* email = NULL;

    curl_global_init(CURL_GLOBAL_DEFAULT);
    curl = curl_easy_init();

    if(curl) {
        curl_easy_setopt(curl, CURLOPT_URL, email_url);
        curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, WriteCallback);
        curl_easy_setopt(curl, CURLOPT_WRITEDATA, &email);

        res = curl_easy_perform(curl);
        if(res!= CURLE_OK) {
            fprintf(stderr, "curl_easy_perform() failed: %s\n", curl_easy_strerror(res));
        }

        curl_easy_cleanup(curl);
    }

    return email;
}

int main(int argc, char** argv) {
    if(argc!= 2) {
        fprintf(stderr, "Usage: %s <email_url>\n", argv[0]);
        return 1;
    }

    Email* email = fetch_email(argv[1]);
    if(email) {
        print_email(email);
        free_email(email);
    }

    curl_global_cleanup();
    return 0;
}