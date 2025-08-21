//MISTRAL-7B DATASET v1.0 Category: Building a FTP Client ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <errno.h>
#include <curl/curl.h>

#define BUF_SIZE 1024

size_t write_callback(void *contents, size_t size, size_t nmemb, void *userp) {
    size_t realsize = size * nmemb;
    fwrite(contents, size, realsize, stdout);
    return realsize;
}

int main(int argc, char *argv[]) {
    CURL *curl;
    CURLcode res;
    if (argc != 4) {
        fprintf(stderr, "Usage: %s <ftp_host> <username> <password>\n", argv[0]);
        return EXIT_FAILURE;
    }

    curl = curl_easy_init();
    if (curl) {
        curl_easy_setopt(curl, CURLOPT_URL, argv[1]);
        curl_easy_setopt(curl, CURLOPT_USERNAME, argv[2]);
        curl_easy_setopt(curl, CURLOPT_PASSWORD, argv[3]);

        curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, write_callback);

        res = curl_easy_perform(curl);
        if (res != CURLE_OK) {
            fprintf(stderr, "FTP client: %s\n", curl_easy_strerror(res));
            curl_easy_cleanup(curl);
            return EXIT_FAILURE;
        }

        printf("Connected to FTP server.\n");
        printf("Retrieving file...\n");

        curl_easy_setopt(curl, CURLOPT_URL, "/path/to/file.txt");
        res = curl_easy_perform(curl);
        if (res != CURLE_OK) {
            fprintf(stderr, "Failed to retrieve file: %s\n", curl_easy_strerror(res));
            curl_easy_cleanup(curl);
            return EXIT_FAILURE;
        }

        printf("File retrieval successful.\n");
        printf("Disconnecting from FTP server...\n");

        curl_easy_cleanup(curl);
    }
    else {
        fprintf(stderr, "FTP client initialization failed: %s\n", curl_easy_strerror(CURLE_FAILED_INIT));
        return EXIT_FAILURE;
    }

    return EXIT_SUCCESS;
}