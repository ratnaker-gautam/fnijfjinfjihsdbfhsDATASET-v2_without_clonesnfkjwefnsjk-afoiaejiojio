//Falcon-180B DATASET v1.0 Category: Building a IMAP Client ; Style: immersive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <curl/curl.h>

size_t WriteCallback(void* contents, size_t size, size_t nmemb, void* userp)
{
    size_t realsize = size * nmemb;
    char* data = (char*)contents;

    //printf("Received %zu bytes of data\n", realsize);
    fwrite(data, realsize, 1, stdout);

    return realsize;
}

int main()
{
    CURL* curl;
    CURLcode res;

    curl_global_init(CURL_GLOBAL_DEFAULT);

    curl = curl_easy_init();

    if(curl)
    {
        struct curl_slist* headers = NULL;
        char* username = "your_username";
        char* password = "your_password";
        char* url = "imap.gmail.com:993";

        headers = curl_slist_append(headers, "Authorization: Basic ");
        headers = curl_slist_append(headers, (char*)curl_easy_escape(curl, username, 0));
        headers = curl_slist_append(headers, (char*)curl_easy_escape(curl, password, 0));

        curl_easy_setopt(curl, CURLOPT_URL, url);
        curl_easy_setopt(curl, CURLOPT_CUSTOMREQUEST, "LOGIN");
        curl_easy_setopt(curl, CURLOPT_HTTPHEADER, headers);
        curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, WriteCallback);

        res = curl_easy_perform(curl);

        if(res!= CURLE_OK)
        {
            fprintf(stderr, "curl_easy_perform() failed: %s\n",
                    curl_easy_strerror(res));
        }
        else
        {
            printf("LOGIN successful\n");
        }

        curl_easy_cleanup(curl);
    }

    curl_global_cleanup();

    return 0;
}