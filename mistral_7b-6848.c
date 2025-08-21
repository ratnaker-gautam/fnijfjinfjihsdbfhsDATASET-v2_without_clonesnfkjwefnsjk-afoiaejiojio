//MISTRAL-7B DATASET v1.0 Category: Building a FTP Client ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <curl/curl.h>

#define BUFFER_SIZE 2048

size_t write_data(void *ptr, size_t size, size_t nmemb, FILE *stream) {
    size_t written = fwrite(ptr, size, nmemb, stream);
    return written;
}

int download(CURL *curl, const char *url, const char *output_file) {
    FILE *fp;
    CURLcode res;

    fp = fopen(output_file, "wb");
    if(fp == NULL) {
        fprintf(stderr, "Error: Failed to open %s for writing.\n", output_file);
        return 1;
    }

    res = curl_easy_setopt(curl, CURLOPT_URL, url);
    if(res != CURLE_OK) {
        fprintf(stderr, "Error: Failed to set URL %s.\n", url);
        fclose(fp);
        return 1;
    }

    res = curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, write_data);
    res = curl_easy_setopt(curl, CURLOPT_WRITEDATA, fp);

    res = curl_easy_perform(curl);
    if(res != CURLE_OK) {
        fprintf(stderr, "Error: Failed to download %s.\n", url);
        fclose(fp);
        return 1;
    }

    fclose(fp);
    return 0;
}

int main(int argc, char *argv[]) {
    CURL *curl;
    CURLcode res;

    curl = curl_easy_init();

    if(curl) {
        if(argc != 3) {
            fprintf(stderr, "Usage: %s <url> <output_file>\n", argv[0]);
            curl_easy_cleanup(curl);
            return 1;
        }

        res = download(curl, argv[1], argv[2]);
        if(res != CURLE_OK) {
            fprintf(stderr, "Error: Failed to download %s.\n", argv[1]);
            curl_easy_cleanup(curl);
            return 1;
        }

        curl_easy_cleanup(curl);
    }

    return 0;
}