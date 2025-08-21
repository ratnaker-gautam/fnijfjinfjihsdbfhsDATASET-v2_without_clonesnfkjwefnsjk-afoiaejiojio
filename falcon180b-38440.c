//Falcon-180B DATASET v1.0 Category: Website Uptime Monitor ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <curl/curl.h>

#define MAX_URL_LEN 1024
#define TIMEOUT 10
#define INTERVAL 60

typedef struct {
    char url[MAX_URL_LEN];
    int status;
    int response_time;
} website_t;

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Usage: %s <website_list_file>\n", argv[0]);
        return 1;
    }

    FILE *f = fopen(argv[1], "r");
    if (f == NULL) {
        printf("Error opening file: %s\n", argv[1]);
        return 1;
    }

    int num_websites = 0;
    website_t websites[100];
    char line[MAX_URL_LEN];

    while (fgets(line, MAX_URL_LEN, f)!= NULL) {
        strcpy(websites[num_websites].url, line);
        num_websites++;
        if (num_websites == 100) {
            break;
        }
    }

    fclose(f);

    curl_global_init(CURL_GLOBAL_DEFAULT);

    while (1) {
        for (int i = 0; i < num_websites; i++) {
            CURL *curl;
            CURLcode res;

            curl_global_init(CURL_GLOBAL_DEFAULT);
            curl = curl_easy_init();

            if(curl) {
                curl_easy_setopt(curl, CURLOPT_URL, websites[i].url);
                curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, NULL);
                curl_easy_setopt(curl, CURLOPT_WRITEDATA, NULL);
                curl_easy_setopt(curl, CURLOPT_NOPROGRESS, 0L);
                curl_easy_setopt(curl, CURLOPT_TIMEOUT, TIMEOUT);
                curl_easy_setopt(curl, CURLOPT_CONNECTTIMEOUT, TIMEOUT);

                res = curl_easy_perform(curl);

                if(res!= CURLE_OK) {
                    printf("curl_easy_perform() failed: %s\n",
                            curl_easy_strerror(res));
                } else {
                    long response_code;
                    curl_easy_getinfo(curl, CURLINFO_RESPONSE_CODE, &response_code);
                    websites[i].status = response_code;
                    websites[i].response_time = 0;
                }

                curl_easy_cleanup(curl);
            }

            sleep(INTERVAL);
        }
    }

    curl_global_cleanup();
    return 0;
}