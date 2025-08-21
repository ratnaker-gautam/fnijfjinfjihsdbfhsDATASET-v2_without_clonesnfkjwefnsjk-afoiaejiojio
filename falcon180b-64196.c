//Falcon-180B DATASET v1.0 Category: Building a IMAP Client ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <curl/curl.h>

#define IMAP_SERVER "imap.example.com"
#define IMAP_PORT 993
#define IMAP_USERNAME "username"
#define IMAP_PASSWORD "password"

size_t WriteCallback(void *contents, size_t size, size_t nmemb, void *userp) {
    size_t realsize = size * nmemb;
    char *data = (char*)malloc(realsize + 1);
    if(data == NULL) {
        return 0;
    }
    memcpy(data, contents, realsize);
    data[realsize] = '\0';
    printf("%s", data);
    free(data);
    return realsize;
}

int main() {
    CURL *curl;
    CURLcode res;

    curl_global_init(CURL_GLOBAL_DEFAULT);
    curl = curl_easy_init();

    if(curl) {
        struct curl_slist *recipients = NULL;
        char buffer[1024];

        sprintf(buffer, "LOGIN %s %s", IMAP_USERNAME, IMAP_PASSWORD);
        recipients = curl_slist_append(recipients, buffer);

        curl_easy_setopt(curl, CURLOPT_URL, "imap://" IMAP_USERNAME ":" IMAP_PASSWORD "@" IMAP_SERVER ":993/");
        curl_easy_setopt(curl, CURLOPT_CUSTOMREQUEST, "LOGIN");
        curl_easy_setopt(curl, CURLOPT_POSTFIELDS, recipients);
        curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, WriteCallback);

        res = curl_easy_perform(curl);
        if(res!= CURLE_OK) {
            printf("curl_easy_perform() failed: %s\n", curl_easy_strerror(res));
        } else {
            printf("Login successful\n");
        }

        curl_easy_cleanup(curl);
        curl_slist_free_all(recipients);
    }

    curl_global_cleanup();
    return 0;
}