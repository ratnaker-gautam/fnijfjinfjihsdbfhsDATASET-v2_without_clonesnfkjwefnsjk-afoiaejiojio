//Falcon-180B DATASET v1.0 Category: Building a HTTP Client ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <curl/curl.h>

size_t WriteCallback(void *contents, size_t size, size_t nmemb, void *userp)
{
    size_t realsize = size * nmemb;
    char *data = (char*)malloc(realsize + 1);
    if(data)
    {
        memcpy(data, contents, realsize);
        data[realsize] = '\0';
        // do something with the data
        printf("%s", data);
        free(data);
    }
    return realsize;
}

int main(int argc, char *argv[])
{
    CURL *curl;
    CURLcode res;

    curl_global_init(CURL_GLOBAL_DEFAULT);
    curl = curl_easy_init();

    if(curl)
    {
        struct curl_slist *headers = NULL;
        headers = curl_slist_append(headers, "User-Agent: My HTTP Client");
        curl_easy_setopt(curl, CURLOPT_HTTPHEADER, headers);

        curl_easy_setopt(curl, CURLOPT_URL, "http://example.com");
        curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, WriteCallback);
        res = curl_easy_perform(curl);

        if(res!= CURLE_OK)
        {
            printf("curl_easy_perform() failed: %s\n",
                    curl_easy_strerror(res));
        }
        else
        {
            printf("Request completed successfully\n");
        }

        curl_easy_cleanup(curl);
        curl_global_cleanup();
    }
    return 0;
}