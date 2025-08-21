//Falcon-180B DATASET v1.0 Category: Building a IMAP Client ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <openssl/ssl.h>
#include <openssl/err.h>
#include <curl/curl.h>
#include <curl/easy.h>

#define IMAP_HOST "imap.gmail.com"
#define IMAP_PORT 993
#define IMAP_USER "your_email@gmail.com"
#define IMAP_PASS "your_password"

size_t WriteCallback(void* contents, size_t size, size_t nmemb, void* userp)
{
    size_t realsize = size * nmemb;
    char* data = (char*)contents;
    printf("%s", data);
    return realsize;
}

int main()
{
    CURL* curl;
    CURLcode res;

    curl_global_init(CURL_GLOBAL_DEFAULT);

    curl = curl_easy_init();

    if(curl) {
        struct curl_slist* headers = NULL;
        char* imap_url = NULL;

        imap_url = malloc(strlen(IMAP_USER) + strlen(IMAP_PASS) + 50);
        if(imap_url == NULL) {
            printf("Memory error\n");
            exit(1);
        }

        sprintf(imap_url, "imaps://%s:%s@%s:%d", IMAP_USER, IMAP_PASS, IMAP_HOST, IMAP_PORT);

        headers = curl_slist_append(headers, "Authorization: Basic ");
        headers = curl_slist_append(headers, imap_url);

        curl_easy_setopt(curl, CURLOPT_URL, imap_url);
        curl_easy_setopt(curl, CURLOPT_CUSTOMREQUEST, "SELECT INBOX");
        curl_easy_setopt(curl, CURLOPT_HTTPHEADER, headers);
        curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, WriteCallback);

        res = curl_easy_perform(curl);

        if(res!= CURLE_OK) {
            printf("curl_easy_perform() failed: %s\n", curl_easy_strerror(res));
        } else {
            printf("curl_easy_perform() success\n");
        }

        curl_easy_cleanup(curl);
        curl_slist_free_all(headers);
        free(imap_url);
    }

    curl_global_cleanup();

    return 0;
}