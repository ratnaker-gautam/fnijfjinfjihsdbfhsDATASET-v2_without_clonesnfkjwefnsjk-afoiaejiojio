//Falcon-180B DATASET v1.0 Category: Building a HTTP Client ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <curl/curl.h>

size_t WriteCallback(void *contents, size_t size, size_t nmemb, void *userp)
{
    size_t realsize = size * nmemb;
    char *data = (char*)malloc(realsize + 1);
    if(data == NULL)
    {
        return 0;
    }
    memcpy(data, contents, realsize);
    data[realsize] = '\0';
    *(char**)userp = data;
    return realsize;
}

int main()
{
    CURL *curl;
    CURLcode res;
    char *url = "https://jsonplaceholder.typicode.com/posts/1";
    char *output = NULL;

    curl_global_init(CURL_GLOBAL_DEFAULT);
    curl = curl_easy_init();

    if(curl)
    {
        curl_easy_setopt(curl, CURLOPT_URL, url);
        curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, WriteCallback);
        curl_easy_setopt(curl, CURLOPT_WRITEDATA, &output);

        res = curl_easy_perform(curl);
        if(res!= CURLE_OK)
        {
            fprintf(stderr, "curl_easy_perform() failed: %s\n",
                    curl_easy_strerror(res));
        }
        else
        {
            printf("Output:\n%s\n", output);
            free(output);
        }

        curl_easy_cleanup(curl);
    }

    curl_global_cleanup();
    return 0;
}