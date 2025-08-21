//Falcon-180B DATASET v1.0 Category: Building a HTTP Client ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <curl/curl.h>

size_t WriteCallback(void* contents, size_t size, size_t nmemb, void* userp)
{
    ((char*)userp)[size * nmemb] = '\0';
    return size * nmemb;
}

int main(int argc, char** argv)
{
    CURL* curl;
    CURLcode res;
    char url[100];
    char readBuffer[100];

    curl_global_init(CURL_GLOBAL_DEFAULT);
    curl = curl_easy_init();

    if(curl)
    {
        // set the URL to fetch
        strcpy(url, "http://www.example.com");

        // set the write callback function
        curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, WriteCallback);

        // set the read buffer
        curl_easy_setopt(curl, CURLOPT_READFUNCTION, NULL);
        curl_easy_setopt(curl, CURLOPT_READDATA, readBuffer);
        curl_easy_setopt(curl, CURLOPT_READFUNCTION, NULL);

        // set the URL to fetch
        curl_easy_setopt(curl, CURLOPT_URL, url);

        // perform the fetch
        res = curl_easy_perform(curl);

        // check for errors
        if(res!= CURLE_OK)
            fprintf(stderr, "curl_easy_perform() failed: %s\n",
                    curl_easy_strerror(res));

        // cleanup
        curl_easy_cleanup(curl);
    }

    curl_global_cleanup();
    return 0;
}