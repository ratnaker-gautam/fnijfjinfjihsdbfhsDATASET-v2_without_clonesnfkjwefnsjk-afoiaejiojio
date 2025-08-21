//Falcon-180B DATASET v1.0 Category: Website Uptime Monitor ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <curl/curl.h>
#include <sys/time.h>

#define MAX_URL_LEN 1024

struct url_data {
    char url[MAX_URL_LEN];
    int status;
    time_t last_checked;
};

size_t WriteCallback(void *contents, size_t size, size_t nmemb, void *userp)
{
    return size * nmemb;
}

int main()
{
    CURL *curl;
    FILE *file;
    char buffer[1024];
    struct url_data urls[10];
    int num_urls = 0;
    int i;

    curl_global_init(CURL_GLOBAL_DEFAULT);
    curl = curl_easy_init();

    if(curl) {
        // Read list of URLs from file
        file = fopen("urls.txt", "r");
        if(file) {
            while(fgets(buffer, sizeof(buffer), file)) {
                if(strlen(buffer) > 0 && buffer[strlen(buffer) - 1] == '\n') {
                    buffer[strlen(buffer) - 1] = '\0';
                }
                strcpy(urls[num_urls].url, buffer);
                urls[num_urls].status = -1;
                num_urls++;
            }
            fclose(file);
        }

        // Check each URL
        for(i = 0; i < num_urls; i++) {
            curl_easy_setopt(curl, CURLOPT_URL, urls[i].url);
            curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, WriteCallback);
            curl_easy_setopt(curl, CURLOPT_WRITEDATA, &buffer);

            curl_easy_perform(curl);

            if(strstr(buffer, "200 OK")) {
                urls[i].status = 200;
            } else {
                urls[i].status = -1;
            }

            gettimeofday(&urls[i].last_checked, NULL);
        }

        // Write updated list of URLs to file
        file = fopen("urls.txt", "w");
        if(file) {
            for(i = 0; i < num_urls; i++) {
                fprintf(file, "%s\n", urls[i].url);
            }
            fclose(file);
        }

        curl_easy_cleanup(curl);
        curl_global_cleanup();
    }

    return 0;
}