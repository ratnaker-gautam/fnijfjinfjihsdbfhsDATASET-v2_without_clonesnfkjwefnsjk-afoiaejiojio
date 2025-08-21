//Falcon-180B DATASET v1.0 Category: Website Uptime Monitor ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <curl/curl.h>
#include <time.h>

struct website {
    char *url;
    int interval;
};

size_t write_data(void *ptr, size_t size, size_t nmemb, FILE *stream) {
    return fwrite(ptr, size, nmemb, stream);
}

int main() {
    CURL *curl;
    FILE *fp;
    struct website websites[] = {{"http://example.com", 60}, {"http://google.com", 60}};
    int num_websites = sizeof(websites) / sizeof(websites[0]);

    curl_global_init(CURL_GLOBAL_DEFAULT);
    curl = curl_easy_init();

    if (curl) {
        for (int i = 0; i < num_websites; i++) {
            curl_easy_setopt(curl, CURLOPT_URL, websites[i].url);
            curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, write_data);
            curl_easy_setopt(curl, CURLOPT_WRITEDATA, stdout);

            fp = fopen("website_status.txt", "a+");
            fprintf(fp, "Checking %s...\n", websites[i].url);
            fclose(fp);

            CURLcode res = curl_easy_perform(curl);

            if (res!= CURLE_OK) {
                fprintf(stderr, "Failed to check %s: %s\n", websites[i].url, curl_easy_strerror(res));
            } else {
                fprintf(stdout, "%s is up\n", websites[i].url);
            }

            fflush(stdout);
        }

        curl_easy_cleanup(curl);
    }

    curl_global_cleanup();
    return 0;
}