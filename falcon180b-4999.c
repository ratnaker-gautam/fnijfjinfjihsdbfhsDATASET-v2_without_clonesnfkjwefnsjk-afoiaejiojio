//Falcon-180B DATASET v1.0 Category: Website Uptime Monitor ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <curl/curl.h>
#include <sys/timeb.h>

#define MAX_URL_LEN 1024
#define CHECK_INTERVAL 60

typedef struct {
    char url[MAX_URL_LEN];
    char last_response[MAX_URL_LEN];
    time_t last_check;
} website_t;

size_t write_data(void *ptr, size_t size, size_t nmemb, void *stream) {
    FILE *file = (FILE *) stream;
    return fwrite(ptr, size, nmemb, file);
}

int check_website(website_t *website) {
    CURL *curl;
    CURLcode res;
    FILE *file;
    char readBuffer[CURL_MAX_WRITE_SIZE];

    curl_global_init(CURL_GLOBAL_DEFAULT);
    curl = curl_easy_init();

    if(curl) {
        sprintf(website->url, "http://%s", website->url);
        curl_easy_setopt(curl, CURLOPT_URL, website->url);
        curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, write_data);
        curl_easy_setopt(curl, CURLOPT_WRITEDATA, stdout);
        res = curl_easy_perform(curl);

        if(res!= CURLE_OK) {
            fprintf(stderr, "curl_easy_perform() failed: %s\n",
                    curl_easy_strerror(res));
        } else {
            file = fopen("website_response.txt", "w");
            if(file) {
                fprintf(file, "%s", website->last_response);
                fclose(file);
            }
        }

        curl_easy_cleanup(curl);
    }

    curl_global_cleanup();
    return res;
}

int main() {
    website_t website;

    strcpy(website.url, "http://example.com");
    strcpy(website.last_response, "");
    website.last_check = 0;

    while(1) {
        time_t current_time = time(NULL);

        if(difftime(current_time, website.last_check) >= CHECK_INTERVAL) {
            int check_result = check_website(&website);

            if(check_result == CURLE_OK) {
                printf("Website is up and running.\n");
            } else {
                printf("Website is down.\n");
            }

            strcpy(website.last_response, "");
            website.last_check = current_time;
        }

        sleep(1);
    }

    return 0;
}