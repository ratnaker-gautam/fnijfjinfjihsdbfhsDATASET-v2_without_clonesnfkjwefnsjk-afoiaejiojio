//Falcon-180B DATASET v1.0 Category: Internet Speed Test Application ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <curl/curl.h>
#include <unistd.h>

#define SERVER "www.speedtest.net"
#define PORT "80"
#define PATH "/speedtest"
#define USER_AGENT "Mozilla/5.0 (Windows NT 10.0; Win64; x64) AppleWebKit/537.36 (KHTML, like Gecko) Chrome/58.0.3029.110 Safari/537.3"

size_t WriteCallback(void* contents, size_t size, size_t nmemb, void* userp)
{
    return size * nmemb;
}

int main()
{
    CURL* curl;
    CURLcode res;
    char readBuffer[1024];
    int bytesRead;
    struct curl_slist* headers = NULL;
    char url[100];

    curl_global_init(CURL_GLOBAL_DEFAULT);
    curl = curl_easy_init();

    if (curl)
    {
        sprintf(url, "http://%s:%s%s", SERVER, PORT, PATH);
        headers = curl_slist_append(headers, "User-Agent: " USER_AGENT);
        curl_easy_setopt(curl, CURLOPT_URL, url);
        curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, WriteCallback);
        curl_easy_setopt(curl, CURLOPT_WRITEDATA, &readBuffer);
        curl_easy_setopt(curl, CURLOPT_HTTPHEADER, headers);

        res = curl_easy_perform(curl);
        if (res!= CURLE_OK)
        {
            fprintf(stderr, "curl_easy_perform() failed: %s\n",
                    curl_easy_strerror(res));
        }
        else
        {
            printf("Speed test results:\n%s", readBuffer);
        }

        curl_easy_cleanup(curl);
        curl_slist_free_all(headers);
    }

    curl_global_cleanup();
    return 0;
}