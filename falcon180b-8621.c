//Falcon-180B DATASET v1.0 Category: Building a IMAP Client ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <curl/curl.h>

struct imap_data {
    char *username;
    char *password;
    char *server;
    char *mailbox;
};

size_t WriteCallback(void *contents, size_t size, size_t nmemb, void *userp) {
    char *buffer = (char*)malloc(size * nmemb);
    memcpy(buffer, contents, size * nmemb);
    printf("%s", buffer);
    free(buffer);
    return size * nmemb;
}

int main(int argc, char *argv[]) {
    if (argc < 6) {
        printf("Usage: %s <username> <password> <server> <mailbox>\n", argv[0]);
        return 1;
    }

    struct imap_data data;
    data.username = argv[1];
    data.password = argv[2];
    data.server = argv[3];
    data.mailbox = argv[4];

    CURL *curl;
    CURLcode res;

    curl_global_init(CURL_GLOBAL_DEFAULT);
    curl = curl_easy_init();

    if (curl) {
        char url[100];
        sprintf(url, "imap://%s:%s@%s:%d/%s", data.username, data.password, data.server, 993, data.mailbox);
        curl_easy_setopt(curl, CURLOPT_URL, url);
        curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, WriteCallback);
        res = curl_easy_perform(curl);

        if (res!= CURLE_OK)
            fprintf(stderr, "curl_easy_perform() failed: %s\n",
                    curl_easy_strerror(res));

        curl_easy_cleanup(curl);
    }

    curl_global_cleanup();

    return 0;
}