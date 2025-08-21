//Falcon-180B DATASET v1.0 Category: Building a IMAP Client ; Style: lively
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <curl/curl.h>
#include <openssl/ssl.h>

#define MAX_URL_SIZE 1024
#define MAX_RESPONSE_SIZE 1024 * 10

static size_t WriteCallback(void *contents, size_t size, size_t nmemb, void *userp)
{
    size_t realsize = size * nmemb;
    char *buffer = (char *)malloc(realsize + 1);
    if (buffer) {
        memcpy(buffer, contents, realsize);
        buffer[realsize] = '\0';
        (*(char **)userp) = buffer;
    }
    return realsize;
}

int main()
{
    CURL *curl;
    CURLcode res;
    char imap_url[MAX_URL_SIZE];
    char *response = NULL;
    long response_code;

    curl_global_init(CURL_GLOBAL_DEFAULT);
    curl = curl_easy_init();

    if (curl) {
        sprintf(imap_url, "imap://user:password@imap.gmail.com/INBOX");
        curl_easy_setopt(curl, CURLOPT_URL, imap_url);
        curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, WriteCallback);
        curl_easy_setopt(curl, CURLOPT_WRITEDATA, &response);
        res = curl_easy_perform(curl);
        if (res!= CURLE_OK)
            fprintf(stderr, "curl_easy_perform() failed: %s\n",
                    curl_easy_strerror(res));
        else {
            curl_easy_getinfo(curl, CURLINFO_RESPONSE_CODE, &response_code);
            printf("Response code: %ld\n", response_code);
            printf("Response:\n%s\n", response);
        }
        curl_easy_cleanup(curl);
        curl_global_cleanup();
    }
    return 0;
}