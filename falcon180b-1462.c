//Falcon-180B DATASET v1.0 Category: Building a FTP Client ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <curl/curl.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <unistd.h>

#define BUFFER_SIZE 1024

static size_t WriteCallback(void* contents, size_t size, size_t nmemb, void* userp)
{
    FILE* file = (FILE*)userp;
    return fwrite(contents, size, nmemb, file);
}

static int ProgressCallback(void* clientp, curl_off_t dltotal, curl_off_t dlnow, curl_off_t ultotal, curl_off_t ulnow)
{
    double progress = (double)dlnow / dltotal * 100.0;
    printf("%.2f%%\r", progress);
    fflush(stdout);
    return 0;
}

int main(int argc, char** argv)
{
    if (argc!= 4)
    {
        printf("Usage: %s <username> <password> <remote_file>\n", argv[0]);
        return 1;
    }

    CURL* curl = curl_easy_init();
    if (!curl)
    {
        printf("Failed to initialize curl\n");
        return 1;
    }

    char url[512];
    sprintf(url, "ftp://%s:%s@%s", argv[1], argv[2], argv[3]);

    FILE* file = fopen(argv[3], "wb");
    if (!file)
    {
        printf("Failed to open file for writing\n");
        return 1;
    }

    curl_easy_setopt(curl, CURLOPT_URL, url);
    curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, WriteCallback);
    curl_easy_setopt(curl, CURLOPT_WRITEDATA, file);
    curl_easy_setopt(curl, CURLOPT_NOPROGRESS, 0L);
    curl_easy_setopt(curl, CURLOPT_PROGRESSFUNCTION, ProgressCallback);
    curl_easy_setopt(curl, CURLOPT_PROGRESSDATA, NULL);

    CURLcode res = curl_easy_perform(curl);
    if (res!= CURLE_OK)
    {
        printf("Failed to download file: %s\n", curl_easy_strerror(res));
        fclose(file);
        return 1;
    }

    fclose(file);
    curl_easy_cleanup(curl);

    return 0;
}