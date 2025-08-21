//Falcon-180B DATASET v1.0 Category: Building a HTTP Client ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <curl/curl.h>

size_t WriteCallback(void *contents, size_t size, size_t nmemb, void *userp)
{
    ((char*)userp)[(size_t)size*nmemb] = '\0';
    return size * nmemb;
}

int main()
{
    CURL *curl;
    CURLcode res;
    char url[100];
    char response[1000000];
    curl_global_init(CURL_GLOBAL_DEFAULT);
    curl = curl_easy_init();
    if(curl) 
    {
        // set url
        strcpy(url, "http://example.com");
        // set user agent
        curl_easy_setopt(curl, CURLOPT_USERAGENT, "Mozilla/5.0 (Windows NT 6.1; WOW64; rv:40.0) Gecko/20100101 Firefox/40.1");
        // set callback
        curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, WriteCallback);
        // set data
        curl_easy_setopt(curl, CURLOPT_WRITEDATA, response);
        // set options
        curl_easy_setopt(curl, CURLOPT_URL, url);
        curl_easy_setopt(curl, CURLOPT_CUSTOMREQUEST, "GET");
        curl_easy_setopt(curl, CURLOPT_TIMEOUT, 20L);
        // perform request
        res = curl_easy_perform(curl);
        // check for errors
        if(res!= CURLE_OK)
        {
            fprintf(stderr, "curl_easy_perform() failed: %s\n",
                    curl_easy_strerror(res));
        }
        else
        {
            printf("Response:\n%s\n", response);
        }
        // cleanup
        curl_easy_cleanup(curl);
    }
    curl_global_cleanup();
    return 0;
}