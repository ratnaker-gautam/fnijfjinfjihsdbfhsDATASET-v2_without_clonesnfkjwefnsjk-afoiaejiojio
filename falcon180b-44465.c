//Falcon-180B DATASET v1.0 Category: Building a HTTP Client ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <curl/curl.h>

// function to print usage instructions
void print_usage()
{
    printf("Usage:./http_client [URL]\n");
    exit(1);
}

// function to handle response data
size_t WriteCallback(void* contents, size_t size, size_t nmemb, void* userp)
{
    ((char*)userp)[size * nmemb] = '\0';
    printf("%s", (char*)userp);
    return size * nmemb;
}

// function to perform HTTP request
int main(int argc, char* argv[])
{
    if (argc!= 2)
    {
        print_usage();
    }

    // initialize cURL
    CURL* curl = curl_easy_init();
    if (curl == NULL)
    {
        printf("Error initializing cURL\n");
        exit(1);
    }

    // set cURL options
    curl_easy_setopt(curl, CURLOPT_URL, argv[1]);
    curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, WriteCallback);

    // perform HTTP request
    CURLcode res = curl_easy_perform(curl);
    if (res!= CURLE_OK)
    {
        printf("Error performing HTTP request: %s\n", curl_easy_strerror(res));
        exit(1);
    }

    // cleanup cURL
    curl_easy_cleanup(curl);

    return 0;
}