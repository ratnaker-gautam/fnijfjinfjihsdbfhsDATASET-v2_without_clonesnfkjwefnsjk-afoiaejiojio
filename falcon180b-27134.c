//Falcon-180B DATASET v1.0 Category: Building a IMAP Client ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <curl/curl.h>
#include <openssl/ssl.h>

size_t WriteCallback(void* contents, size_t size, size_t nmemb, void* userp) {
    size_t realsize = size * nmemb;
    char* data = (char*)malloc(realsize + 1);
    memcpy(data, contents, realsize);
    data[realsize] = '\0';
    printf("%s", data);
    free(data);
    return realsize;
}

void imap_login(CURL* curl, const char* username, const char* password) {
    char url[100];
    sprintf(url, "imap://%s:%s@imap.gmail.com:993", username, password);
    curl_easy_setopt(curl, CURLOPT_URL, url);
    curl_easy_setopt(curl, CURLOPT_CUSTOMREQUEST, "LOGIN");
    curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, WriteCallback);
}

void imap_list(CURL* curl) {
    char url[100];
    sprintf(url, "imap://imap.gmail.com:993/INBOX");
    curl_easy_setopt(curl, CURLOPT_URL, url);
    curl_easy_setopt(curl, CURLOPT_CUSTOMREQUEST, "LIST");
    curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, WriteCallback);
}

void imap_fetch(CURL* curl, int message_number) {
    char url[100];
    sprintf(url, "imap://imap.gmail.com:993/INBOX/%d", message_number);
    curl_easy_setopt(curl, CURLOPT_URL, url);
    curl_easy_setopt(curl, CURLOPT_CUSTOMREQUEST, "FETCH");
    curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, WriteCallback);
}

int main() {
    CURL* curl;
    CURLcode res;

    curl_global_init(CURL_GLOBAL_DEFAULT);
    curl = curl_easy_init();

    if(curl) {
        imap_login(curl, "example@gmail.com", "password");
        imap_list(curl);
        imap_fetch(curl, 1);

        curl_easy_cleanup(curl);
        curl_global_cleanup();
    }

    return 0;
}