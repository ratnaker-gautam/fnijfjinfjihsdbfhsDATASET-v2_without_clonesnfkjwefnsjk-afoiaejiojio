//Falcon-180B DATASET v1.0 Category: Website Uptime Monitor ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <curl/curl.h>
#include <sys/time.h>
#include <unistd.h>

#define MAX_WEBSITE_LEN 256
#define SLEEP_TIME_SEC 60
#define SLEEP_TIME_USEC 0

struct website {
    char name[MAX_WEBSITE_LEN];
    char url[MAX_WEBSITE_LEN];
    int is_up;
};

struct website websites[] = {
    {"Google", "https://www.google.com", 0},
    {"Bing", "https://www.bing.com", 0},
    {"Yahoo", "https://www.yahoo.com", 0},
};

size_t write_data(void *ptr, size_t size, size_t nmemb, FILE *stream) {
    size_t written = fwrite(ptr, size, nmemb, stream);
    return written;
}

int check_website_status(struct website *website) {
    CURL *curl;
    CURLcode res;
    FILE *fp;
    char readBuffer[1024];
    struct timeval timeout;

    curl_global_init(CURL_GLOBAL_DEFAULT);
    curl = curl_easy_init();

    if(curl) {
        timeout.tv_sec = SLEEP_TIME_SEC;
        timeout.tv_usec = SLEEP_TIME_USEC;

        curl_easy_setopt(curl, CURLOPT_URL, website->url);
        curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, write_data);
        curl_easy_setopt(curl, CURLOPT_WRITEDATA, fp);
        curl_easy_setopt(curl, CURLOPT_TIMEOUT, &timeout);
        curl_easy_setopt(curl, CURLOPT_NOPROGRESS, 0L);

        res = curl_easy_perform(curl);

        if(res!= CURLE_OK) {
            fprintf(stderr, "curl_easy_perform() failed: %s\n",
                    curl_easy_strerror(res));
        } else {
            website->is_up = 1;
        }

        curl_easy_cleanup(curl);
    }

    return website->is_up;
}

int main() {
    int i;
    FILE *fp;

    fp = fopen("website_status.txt", "w");
    if(fp == NULL) {
        fprintf(stderr, "Failed to open file: website_status.txt\n");
        exit(1);
    }

    for(i = 0; i < sizeof(websites) / sizeof(struct website); i++) {
        if(check_website_status(&websites[i])) {
            fprintf(fp, "%s is up\n", websites[i].name);
        } else {
            fprintf(fp, "%s is down\n", websites[i].name);
        }
    }

    fclose(fp);

    while(1) {
        sleep(SLEEP_TIME_SEC);
        fp = fopen("website_status.txt", "r");
        if(fp == NULL) {
            fprintf(stderr, "Failed to open file: website_status.txt\n");
            exit(1);
        }

        for(i = 0; i < sizeof(websites) / sizeof(struct website); i++) {
            if(fgets(websites[i].url, MAX_WEBSITE_LEN, fp) == NULL) {
                fprintf(stderr, "Failed to read from file: website_status.txt\n");
                exit(1);
            }

            if(strcmp(websites[i].url, "up") == 0) {
                printf("%s is up\n", websites[i].name);
            } else {
                printf("%s is down\n", websites[i].name);
            }
        }

        fclose(fp);
    }

    return 0;
}