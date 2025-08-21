//Falcon-180B DATASET v1.0 Category: Website Uptime Monitor ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <curl/curl.h>
#include <time.h>

#define MAX_URL_LENGTH 1024
#define MAX_RESPONSE_LENGTH 1024*1024
#define CHECK_INTERVAL 60 // seconds

struct url_data {
    char url[MAX_URL_LENGTH];
    time_t last_check;
    time_t last_response_time;
    int response_code;
    char response[MAX_RESPONSE_LENGTH];
};

size_t WriteCallback(void* contents, size_t size, size_t nmemb, void* userp) {
    struct url_data* data = (struct url_data*)userp;
    if (data->response_code == 200) {
        strncat(data->response, (char*)contents, size*nmemb);
    }
    return size*nmemb;
}

int main() {
    CURL* curl;
    FILE* fp;
    struct url_data urls[10];
    int num_urls = 0;

    curl_global_init(CURL_GLOBAL_DEFAULT);
    curl = curl_easy_init();

    if (curl) {
        fp = fopen("urls.txt", "r");
        if (fp) {
            char line[MAX_URL_LENGTH];
            while (fgets(line, MAX_URL_LENGTH, fp)) {
                if (num_urls >= 10) {
                    break;
                }
                urls[num_urls].url[0] = '\0';
                strncat(urls[num_urls].url, line, strlen(line)-1);
                num_urls++;
            }
            fclose(fp);
        } else {
            printf("Error opening urls.txt\n");
            return 1;
        }

        while (1) {
            for (int i = 0; i < num_urls; i++) {
                CURLcode res;
                curl_easy_setopt(curl, CURLOPT_URL, urls[i].url);
                curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, WriteCallback);
                curl_easy_setopt(curl, CURLOPT_WRITEDATA, &urls[i]);
                res = curl_easy_perform(curl);
                if (res!= CURLE_OK) {
                    printf("Error: %s\n", curl_easy_strerror(res));
                }
                time(&urls[i].last_check);
            }

            sleep(CHECK_INTERVAL);
        }

        curl_easy_cleanup(curl);
        curl_global_cleanup();
    }

    return 0;
}