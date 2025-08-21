//Falcon-180B DATASET v1.0 Category: Building a IMAP Client ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>
#include <curl/curl.h>

#define MAX_MESSAGE_LENGTH 1024

struct Message {
    char subject[100];
    char from[100];
    time_t date;
    char body[MAX_MESSAGE_LENGTH];
};

size_t WriteCallback(void *contents, size_t size, size_t nmemb, void *userp) {
    char *buffer = (char*)malloc(size * nmemb);
    if (buffer == NULL) {
        return 0;
    }
    memcpy(buffer, contents, size * nmemb);
    struct Message *message = (struct Message*)userp;
    strcat(message->body, buffer);
    free(buffer);
    return size * nmemb;
}

void ProcessMessage(struct Message *message) {
    printf("Subject: %s\n", message->subject);
    printf("From: %s\n", message->from);
    printf("Date: %s\n", ctime(&message->date));
    printf("Body:\n%s\n", message->body);
}

int main(int argc, char *argv[]) {
    if (argc!= 6) {
        printf("Usage: %s <host> <port> <username> <password> <folder>\n", argv[0]);
        return 1;
    }

    CURL *curl;
    CURLcode res;

    curl_global_init(CURL_GLOBAL_DEFAULT);
    curl = curl_easy_init();

    if (curl) {
        char url[100];
        sprintf(url, "imap://%s:%s/%s", argv[1], argv[2], argv[4]);

        struct Message message;
        memset(&message, 0, sizeof(struct Message));

        curl_easy_setopt(curl, CURLOPT_URL, url);
        curl_easy_setopt(curl, CURLOPT_USERPWD, argv[3]);
        curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, WriteCallback);
        curl_easy_setopt(curl, CURLOPT_WRITEDATA, &message);

        res = curl_easy_perform(curl);
        if (res!= CURLE_OK) {
            fprintf(stderr, "curl_easy_perform(): %s\n", curl_easy_strerror(res));
        } else {
            ProcessMessage(&message);
        }

        curl_easy_cleanup(curl);
        curl_global_cleanup();
    }

    return 0;
}