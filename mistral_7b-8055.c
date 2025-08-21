//MISTRAL-7B DATASET v1.0 Category: Internet Speed Test Application ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <time.h>
#include <curl/curl.h>

#define BUFFER_SIZE 1024L
#define FILE_SIZE 1024 * 1024L // 1 MB
#define URL "http://example.com/1MB.bin"

static size_t WriteCallback(void *contents, size_t size, size_t nmemb, void *userp) {
    size_t realsize = size * nmemb;
    FILE *fp = (FILE *)userp;
    fwrite(contents, size, realsize, fp);
    return realsize;
}

int main() {
    CURL *curl;
    FILE *fp;
    struct stat file_stat;
    size_t size_downloaded;
    double time_taken;

    curl_global_init(CURL_GLOBAL_DEFAULT);
    curl = curl_easy_init();

    if(curl) {
        fp = fopen("1MB.bin", "wb");
        curl_easy_setopt(curl, CURLOPT_URL, URL);
        curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, WriteCallback);
        curl_easy_setopt(curl, CURLOPT_WRITEDATA, fp);

        curl_easy_perform(curl);
        fclose(fp);

        stat("1MB.bin", &file_stat);
        size_downloaded = file_stat.st_size;
        printf("Downloaded %ld bytes in %ld bytes\n", size_downloaded, FILE_SIZE);

        curl_easy_getinfo(curl, CURLINFO_TOTAL_TIME, &time_taken);
        printf("Download took %f seconds\n", time_taken);

        curl_easy_cleanup(curl);
    }

    curl_global_cleanup();

    return 0;
}