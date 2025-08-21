//Falcon-180B DATASET v1.0 Category: Website Uptime Monitor ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <curl/curl.h>
#include <time.h>

#define MAX_URL_LENGTH 256
#define MAX_RETRY_COUNT 3
#define RETRY_SLEEP_SECONDS 10

struct url_data {
    char url[MAX_URL_LENGTH];
    time_t last_check;
    int status;
};

static size_t WriteCallback(void* contents, size_t size, size_t nmemb, void* userp) {
    ((char*)userp)[size * nmemb] = '\0';
    return size * nmemb;
}

int main() {
    CURL* curl;
    FILE* fp;
    char buffer[1024];
    struct url_data urls[100];
    int num_urls = 0;
    int max_retries = MAX_RETRY_COUNT;

    curl_global_init(CURL_GLOBAL_DEFAULT);
    curl = curl_easy_init();

    if (!curl) {
        fprintf(stderr, "Failed to initialize curl\n");
        return 1;
    }

    fp = fopen("urls.txt", "r");
    if (!fp) {
        fprintf(stderr, "Failed to open urls.txt\n");
        curl_easy_cleanup(curl);
        curl_global_cleanup();
        return 1;
    }

    while (fgets(buffer, sizeof(buffer), fp)) {
        if (num_urls >= 100) {
            fprintf(stderr, "Maximum number of URLs reached\n");
            break;
        }

        if (strlen(buffer) > MAX_URL_LENGTH) {
            fprintf(stderr, "URL too long: %s\n", buffer);
            continue;
        }

        strcpy(urls[num_urls].url, buffer);
        urls[num_urls].last_check = 0;
        urls[num_urls].status = 0;
        num_urls++;
    }

    fclose(fp);

    while (1) {
        time_t now = time(NULL);

        for (int i = 0; i < num_urls; i++) {
            if (now - urls[i].last_check > 60) {
                int retries = 0;

                while (retries < max_retries) {
                    CURLcode res = curl_easy_perform(curl);

                    if (res!= CURLE_OK) {
                        if (res == CURLE_OPERATION_TIMEDOUT) {
                            fprintf(stderr, "Timeout for URL: %s\n", urls[i].url);
                        } else {
                            fprintf(stderr, "Failed to check URL: %s\n", urls[i].url);
                        }

                        retries++;
                        continue;
                    }

                    long response_code;
                    curl_easy_getinfo(curl, CURLINFO_RESPONSE_CODE, &response_code);

                    if (response_code >= 200 && response_code < 400) {
                        urls[i].status = 1;
                    } else {
                        urls[i].status = 0;
                    }

                    urls[i].last_check = now;
                    break;
                }

                if (retries == max_retries) {
                    fprintf(stderr, "Failed to check URL after %d retries: %s\n", max_retries, urls[i].url);
                }
            }
        }

        sleep(10);
    }

    curl_easy_cleanup(curl);
    curl_global_cleanup();

    return 0;
}