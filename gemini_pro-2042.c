//GEMINI-pro DATASET v1.0 Category: Building a FTP Client ; Style: rigorous
#include <curl/curl.h>
#include <stdio.h>
#include <stdlib.h>

#define BUF_SIZE 1024

static size_t write_data(char *ptr, size_t size, size_t nmemb, void *userdata)
{
    FILE *fp = (FILE *)userdata;
    size_t written = fwrite(ptr, size, nmemb, fp);
    return written;
}

int main(int argc, char *argv[])
{
    CURL *curl;
    CURLcode res;
    FILE *fp;
    char buf[BUF_SIZE];

    if (argc < 3) {
        fprintf(stderr, "usage: %s <url> <file>\n", argv[0]);
        return 1;
    }

    curl = curl_easy_init();
    if (!curl) {
        fprintf(stderr, "curl_easy_init() failed\n");
        return 2;
    }

    fp = fopen(argv[2], "wb");
    if (!fp) {
        fprintf(stderr, "fopen() failed\n");
        curl_easy_cleanup(curl);
        return 3;
    }

    curl_easy_setopt(curl, CURLOPT_URL, argv[1]);
    curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, write_data);
    curl_easy_setopt(curl, CURLOPT_WRITEDATA, fp);

    res = curl_easy_perform(curl);
    if (res != CURLE_OK) {
        fprintf(stderr, "curl_easy_perform() failed: %s\n", curl_easy_strerror(res));
        curl_easy_cleanup(curl);
        fclose(fp);
        return 4;
    }

    curl_easy_cleanup(curl);
    fclose(fp);

    return 0;
}