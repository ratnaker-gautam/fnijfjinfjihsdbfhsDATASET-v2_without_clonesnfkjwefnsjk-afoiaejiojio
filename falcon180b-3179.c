//Falcon-180B DATASET v1.0 Category: Internet Speed Test Application ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <curl/curl.h>

#define MAX_URL_LEN 2048

// Callback function for writing downloaded data to a file
size_t WriteCallback(void* contents, size_t size, size_t nmemb, void* userp)
{
    size_t realsize = size * nmemb;
    FILE* file = (FILE*)userp;
    return fwrite(contents, realsize, 1, file);
}

// Callback function for progress updates
int ProgressCallback(void* clientp, curl_off_t dltotal, curl_off_t dlnow, curl_off_t ultotal, curl_off_t ulnow)
{
    double progress = (double)dlnow / (double)dltotal * 100.0;
    printf("%.2f%%\r", progress);
    return 0;
}

int main(int argc, char* argv[])
{
    if (argc!= 2)
    {
        printf("Usage: %s <URL>\n", argv[0]);
        return 1;
    }

    CURL* curl = curl_easy_init();
    if (curl == NULL)
    {
        printf("Failed to initialize curl.\n");
        return 1;
    }

    FILE* file = fopen("download.txt", "wb");
    if (file == NULL)
    {
        printf("Failed to open file for writing.\n");
        curl_easy_cleanup(curl);
        return 1;
    }

    curl_easy_setopt(curl, CURLOPT_URL, argv[1]);
    curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, WriteCallback);
    curl_easy_setopt(curl, CURLOPT_WRITEDATA, file);
    curl_easy_setopt(curl, CURLOPT_NOPROGRESS, 0L);
    curl_easy_setopt(curl, CURLOPT_PROGRESSFUNCTION, ProgressCallback);
    curl_easy_setopt(curl, CURLOPT_PROGRESSDATA, NULL);

    CURLcode res = curl_easy_perform(curl);
    if (res!= CURLE_OK)
    {
        printf("Download failed: %s\n", curl_easy_strerror(res));
        fclose(file);
        curl_easy_cleanup(curl);
        return 1;
    }

    double speed = (double)curl_easy_getinfo(curl, CURLINFO_SPEED_DOWNLOAD, NULL) / 1024.0;
    printf("\nDownload complete. Speed: %.2f kB/s\n", speed);

    fclose(file);
    curl_easy_cleanup(curl);
    return 0;
}