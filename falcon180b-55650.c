//Falcon-180B DATASET v1.0 Category: Browser Plugin ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <curl/curl.h>

// Callback function for writing data to file
size_t WriteCallback(void* buffer, size_t size, size_t nmemb, void* userp)
{
    FILE* file = (FILE*)userp;
    return fwrite(buffer, size, nmemb, file);
}

// Callback function for progress bar
int ProgressCallback(void* clientp, curl_off_t dltotal, curl_off_t dlnow, curl_off_t ultotal, curl_off_t ulnow)
{
    double progress = ((double)dlnow / (double)dltotal) * 100;
    printf("Download progress: %.2f%%\r", progress);
    fflush(stdout);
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
        printf("Error initializing curl\n");
        return 1;
    }

    FILE* file = fopen("download.txt", "wb");
    if (file == NULL)
    {
        printf("Error opening file\n");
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
        printf("Error downloading file: %s\n", curl_easy_strerror(res));
        curl_easy_cleanup(curl);
        fclose(file);
        return 1;
    }

    fclose(file);
    curl_easy_cleanup(curl);

    printf("Download completed successfully!\n");
    return 0;
}