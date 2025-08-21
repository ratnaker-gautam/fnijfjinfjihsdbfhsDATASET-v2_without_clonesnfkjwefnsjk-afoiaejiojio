//Falcon-180B DATASET v1.0 Category: Website Uptime Monitor ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <curl/curl.h>
#include <time.h>

#define WEBSITE "https://www.google.com"
#define TIMEOUT 10

size_t WriteCallback(void *contents, size_t size, size_t nmemb, void *userp)
{
    return size * nmemb;
}

int main()
{
    CURL *curl;
    CURLcode res;
    FILE *file;
    char buffer[1024];
    time_t start_time, end_time;
    double response_time;

    curl_global_init(CURL_GLOBAL_DEFAULT);
    curl = curl_easy_init();

    if(curl)
    {
        curl_easy_setopt(curl, CURLOPT_URL, WEBSITE);
        curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, WriteCallback);
        curl_easy_setopt(curl, CURLOPT_TIMEOUT, TIMEOUT);
        curl_easy_setopt(curl, CURLOPT_NOSIGNAL, 1L);

        res = curl_easy_perform(curl);

        if(res!= CURLE_OK)
        {
            fprintf(stderr, "curl_easy_perform() failed: %s\n",
                    curl_easy_strerror(res));
        }
        else
        {
            start_time = time(NULL);
            file = fopen("website_response.txt", "w");

            if(file)
            {
                while((fgets(buffer, sizeof(buffer), file))!= NULL)
                {
                    printf("%s", buffer);
                }

                fclose(file);
            }

            end_time = time(NULL);
            response_time = difftime(end_time, start_time);

            printf("\nResponse time: %.2lf seconds\n", response_time);
        }

        curl_easy_cleanup(curl);
    }

    curl_global_cleanup();
    return 0;
}