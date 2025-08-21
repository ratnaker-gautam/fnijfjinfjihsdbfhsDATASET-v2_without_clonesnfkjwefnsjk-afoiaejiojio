//Falcon-180B DATASET v1.0 Category: Building a IMAP Client ; Style: Romeo and Juliet
#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <stdlib.h>
#include <curl/curl.h>

#define SERVER "imap.gmail.com"
#define PORT 993
#define USER "romeo@gmail.com"
#define PASS "juliet123"

size_t WriteCallback(void* contents, size_t size, size_t nmemb, void* userp)
{
    ((char*)userp)[(size*nmemb)-1] = '\0';
    return size*nmemb;
}

int main()
{
    CURL* curl;
    CURLcode res;
    char url[100];
    char* response = NULL;
    size_t len = 0;
    FILE* fp;
    char buffer[1024];

    curl_global_init(CURL_GLOBAL_DEFAULT);
    curl = curl_easy_init();

    if(curl)
    {
        sprintf(url, "imap://%s:%s@%s:%d", USER, PASS, SERVER, PORT);
        fp = fopen("output.txt", "w");
        res = curl_easy_setopt(curl, CURLOPT_URL, url);
        res = curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, WriteCallback);
        res = curl_easy_setopt(curl, CURLOPT_WRITEDATA, fp);
        res = curl_easy_perform(curl);
        fclose(fp);
        curl_easy_cleanup(curl);
    }

    if(response)
    {
        printf("Response: %s\n", response);
    }

    curl_global_cleanup();
    return 0;
}