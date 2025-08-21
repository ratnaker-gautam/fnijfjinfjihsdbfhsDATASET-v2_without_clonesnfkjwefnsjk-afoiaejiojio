//Falcon-180B DATASET v1.0 Category: Building a FTP Client ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <curl/curl.h>

static size_t WriteCallback(void* contents, size_t size, size_t nmemb, void* userp) {
    size_t realsize = size * nmemb;
    FILE* file = (FILE*)userp;
    return fwrite(contents, size, nmemb, file);
}

int main(int argc, char* argv[]) {
    if (argc!= 5) {
        printf("Usage: %s <username> <password> <server> <file>\n", argv[0]);
        return 1;
    }

    CURL* curl;
    FILE* file;
    CURLcode res;

    curl_global_init(CURL_GLOBAL_DEFAULT);
    curl = curl_easy_init();

    if (curl) {
        char url[100];
        sprintf(url, "ftp://%s:%s@%s/%s", argv[1], argv[2], argv[3], argv[4]);

        file = fopen(argv[4], "wb");
        if (!file) {
            printf("Failed to open file '%s'\n", argv[4]);
            return 1;
        }

        curl_easy_setopt(curl, CURLOPT_URL, url);
        curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, WriteCallback);
        curl_easy_setopt(curl, CURLOPT_WRITEDATA, file);

        res = curl_easy_perform(curl);
        if (res!= CURLE_OK) {
            printf("Failed to download file: %s\n", curl_easy_strerror(res));
        } else {
            printf("File downloaded successfully\n");
        }

        fclose(file);
        curl_easy_cleanup(curl);
    }

    curl_global_cleanup();
    return 0;
}