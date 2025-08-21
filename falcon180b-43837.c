//Falcon-180B DATASET v1.0 Category: Website Uptime Monitor ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <curl/curl.h>
#include <pthread.h>

#define MAX_URL_LEN 512
#define MAX_THREADS 10
#define MAX_ERRORS 5

typedef struct {
    char url[MAX_URL_LEN];
    char last_response[MAX_URL_LEN];
    int error_count;
    time_t last_check;
} website_t;

void check_website(void *data) {
    website_t *website = (website_t *) data;
    CURL *curl;
    CURLcode res;
    char readBuffer[MAX_URL_LEN];

    curl_global_init(CURL_GLOBAL_DEFAULT);
    curl = curl_easy_init();

    if(curl) {
        sprintf(website->url, "http://%s", website->url);
        res = curl_easy_perform(curl);

        if(res!= CURLE_OK) {
            fprintf(stderr, "Error: %s\n", curl_easy_strerror(res));
        } else {
            curl_easy_getinfo(curl, CURLINFO_RESPONSE_CODE, &website->error_count);
            curl_easy_getinfo(curl, CURLINFO_EFFECTIVE_URL, website->last_response);
            curl_easy_cleanup(curl);
        }
    }

    if(website->error_count == 0) {
        printf("%s is up\n", website->url);
    } else {
        printf("%s is down (Error %d)\n", website->url, website->error_count);
    }

    pthread_exit(NULL);
}

int main() {
    FILE *config_file;
    char line[MAX_URL_LEN];
    website_t websites[MAX_THREADS];
    pthread_t threads[MAX_THREADS];
    int num_websites = 0;

    config_file = fopen("config.txt", "r");

    if(!config_file) {
        fprintf(stderr, "Error: Could not open config.txt\n");
        exit(1);
    }

    while(fgets(line, MAX_URL_LEN, config_file)!= NULL) {
        strcpy(websites[num_websites].url, line);
        num_websites++;
    }

    fclose(config_file);

    for(int i = 0; i < num_websites; i++) {
        pthread_create(&threads[i], NULL, check_website, &websites[i]);
    }

    for(int i = 0; i < num_websites; i++) {
        pthread_join(threads[i], NULL);
    }

    return 0;
}