//Falcon-180B DATASET v1.0 Category: Website Uptime Monitor ; Style: romantic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <curl/curl.h>
#include <sys/timeb.h>

#define MAX_HANDLES 100
#define CHECK_INTERVAL 60 // seconds

struct website_t {
    char *url;
    char *name;
    int handle;
};

struct website_t websites[MAX_HANDLES];
int num_websites = 0;

size_t WriteCallback(void *contents, size_t size, size_t nmemb, void *userp)
{
    ((char*)userp)[size*nmemb] = '\0';
    return size*nmemb;
}

int check_website(int index)
{
    CURL *curl;
    CURLcode res;
    struct timeb now;
    char *response;
    int response_code;

    curl_global_init(CURL_GLOBAL_DEFAULT);
    curl = curl_easy_init();

    if(curl) {
        curl_easy_setopt(curl, CURLOPT_URL, websites[index].url);
        curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, WriteCallback);
        curl_easy_setopt(curl, CURLOPT_WRITEDATA, &response);
        curl_easy_setopt(curl, CURLOPT_TIMEOUT, 10L);
        curl_easy_setopt(curl, CURLOPT_NOSIGNAL, 1L);

        res = curl_easy_perform(curl);
        if(res!= CURLE_OK)
            fprintf(stderr, "curl_easy_perform() failed: %s\n",
                    curl_easy_strerror(res));

        curl_easy_cleanup(curl);
        curl_global_cleanup();

        if(response) {
            response_code = atoi(strtok(response, " "));
            if(response_code >= 200 && response_code < 400) {
                fprintf(stdout, "Website '%s' is up.\n", websites[index].name);
            } else {
                fprintf(stdout, "Website '%s' is down. Response code: %d\n", websites[index].name, response_code);
            }
            free(response);
        }
    }

    return 0;
}

int main()
{
    int i;
    char input[100];

    while(1) {
        for(i=0; i<num_websites; i++) {
            check_website(i);
            sleep(CHECK_INTERVAL);
        }
    }

    return 0;
}