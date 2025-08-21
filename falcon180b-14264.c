//Falcon-180B DATASET v1.0 Category: Website Uptime Monitor ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <curl/curl.h>
#include <time.h>

#define MAX_URL_SIZE 512
#define MAX_STATUS_CODE_SIZE 32

struct URL {
    char url[MAX_URL_SIZE];
    char status_code[MAX_STATUS_CODE_SIZE];
    time_t last_checked;
    time_t next_check;
};

size_t WriteCallback(void *contents, size_t size, size_t nmemb, void *userp) {
    ((char*)userp)[size * nmemb - 1] = '\0';
    return size * nmemb;
}

int main() {
    CURL *curl;
    FILE *config_file;
    char line[MAX_URL_SIZE];
    struct URL urls[100];
    int num_urls = 0;

    curl_global_init(CURL_GLOBAL_DEFAULT);
    curl = curl_easy_init();

    if (curl) {
        config_file = fopen("config.txt", "r");
        if (config_file) {
            while (fgets(line, MAX_URL_SIZE, config_file)) {
                if (num_urls >= 100) {
                    printf("Error: Maximum number of URLs reached.\n");
                    exit(1);
                }
                strcpy(urls[num_urls].url, line);
                num_urls++;
            }
            fclose(config_file);
        } else {
            printf("Error: Config file not found.\n");
            exit(1);
        }

        while (1) {
            time_t current_time = time(NULL);

            for (int i = 0; i < num_urls; i++) {
                if (difftime(current_time, urls[i].last_checked) >= urls[i].next_check) {
                    CURLcode res;

                    curl_easy_setopt(curl, CURLOPT_URL, urls[i].url);
                    curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, WriteCallback);
                    curl_easy_setopt(curl, CURLOPT_WRITEDATA, &urls[i].status_code);

                    res = curl_easy_perform(curl);
                    if (res!= CURLE_OK) {
                        printf("Error: %s\n", curl_easy_strerror(res));
                    } else {
                        urls[i].last_checked = current_time;
                        urls[i].next_check = current_time + 60; // Check every minute
                    }
                }
            }

            sleep(1);
        }

        curl_easy_cleanup(curl);
        curl_global_cleanup();
    }

    return 0;
}