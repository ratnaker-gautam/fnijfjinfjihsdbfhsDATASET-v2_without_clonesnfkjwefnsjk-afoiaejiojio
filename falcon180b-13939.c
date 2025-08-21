//Falcon-180B DATASET v1.0 Category: Building a FTP Client ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <curl/curl.h>

#define MAX_URL_LENGTH 2048
#define BUFFER_SIZE 1024

size_t WriteCallback(void *contents, size_t size, size_t nmemb, void *userp) {
    size_t realsize = size * nmemb;
    FILE *file = (FILE *)userp;
    return fwrite(contents, realsize, 1, file);
}

int main(int argc, char *argv[]) {
    if (argc!= 4) {
        printf("Usage: %s <FTP_server_address> <username> <password>\n", argv[0]);
        return 1;
    }

    CURL *curl;
    CURLcode res;

    curl_global_init(CURL_GLOBAL_DEFAULT);

    curl = curl_easy_init();

    if (curl) {
        char url[MAX_URL_LENGTH];
        sprintf(url, "ftp://%s:%s@%s", argv[1], argv[2], argv[3]);

        curl_easy_setopt(curl, CURLOPT_URL, url);
        curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, WriteCallback);
        curl_easy_setopt(curl, CURLOPT_WRITEDATA, stdout);

        res = curl_easy_perform(curl);

        if (res!= CURLE_OK) {
            printf("FTP transfer failed: %s\n", curl_easy_strerror(res));
        } else {
            printf("FTP transfer completed successfully.\n");
        }

        curl_easy_cleanup(curl);
    }

    curl_global_cleanup();

    return 0;
}