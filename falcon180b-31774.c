//Falcon-180B DATASET v1.0 Category: Website Uptime Monitor ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <curl/curl.h>

#define MAX_URL_LEN 1024
#define MAX_RESPONSE_LEN 10240

struct url_data {
    char url[MAX_URL_LEN];
    char last_response[MAX_RESPONSE_LEN];
    time_t last_check;
};

size_t WriteCallback(void *contents, size_t size, size_t nmemb, void *userp) {
    ((char*)userp)[(size_t)0] = '\0';
    return size * nmemb;
}

int main() {
    CURL *curl;
    FILE *fp;
    char buffer[MAX_RESPONSE_LEN];
    struct url_data urls[10];
    int num_urls = 0;

    curl_global_init(CURL_GLOBAL_DEFAULT);
    curl = curl_easy_init();

    if (curl) {
        fp = fopen("urls.txt", "r");
        if (fp) {
            while (fgets(buffer, MAX_URL_LEN, fp)!= NULL) {
                if (num_urls >= 10) {
                    break;
                }
                strcpy(urls[num_urls].url, buffer);
                urls[num_urls].last_check = time(NULL);
                num_urls++;
            }
            fclose(fp);

            while (1) {
                for (int i = 0; i < num_urls; i++) {
                    curl_easy_setopt(curl, CURLOPT_URL, urls[i].url);
                    curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, WriteCallback);
                    curl_easy_setopt(curl, CURLOPT_WRITEDATA, &(urls[i].last_response));
                    curl_easy_perform(curl);
                    urls[i].last_check = time(NULL);
                }

                sleep(60);
            }
        } else {
            printf("Unable to open urls.txt\n");
        }

        curl_easy_cleanup(curl);
        curl_global_cleanup();
    }

    return 0;
}