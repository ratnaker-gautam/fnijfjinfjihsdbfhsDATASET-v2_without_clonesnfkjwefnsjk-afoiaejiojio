//Falcon-180B DATASET v1.0 Category: Building a FTP Client ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <curl/curl.h>

size_t WriteCallback(void *contents, size_t size, size_t nmemb, void *userp)
{
    FILE *file = (FILE *)userp;
    return fwrite(contents, size, nmemb, file);
}

int progress_callback(void *clientp, curl_off_t dltotal, curl_off_t dlnow, curl_off_t ultotal, curl_off_t ulnow)
{
    double progress = ((double)dlnow / (double)dltotal) * 100;
    printf("Download progress: %.2f%%\r", progress);
    return 0;
}

int main(int argc, char *argv[])
{
    CURL *curl;
    FILE *fp;
    CURLcode res;

    if(argc!= 5)
    {
        printf("Usage: %s <username> <password> <remote_file> <local_file>\n", argv[0]);
        return 1;
    }

    curl_global_init(CURL_GLOBAL_DEFAULT);
    curl = curl_easy_init();

    if(curl)
    {
        char url[100];
        sprintf(url, "ftp://%s:%s@%s", argv[1], argv[2], argv[3]);

        fp = fopen(argv[4], "wb");
        if(!fp)
        {
            printf("Failed to open local file.\n");
            return 1;
        }

        curl_easy_setopt(curl, CURLOPT_URL, url);
        curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, WriteCallback);
        curl_easy_setopt(curl, CURLOPT_WRITEDATA, fp);
        curl_easy_setopt(curl, CURLOPT_NOPROGRESS, 0L);
        curl_easy_setopt(curl, CURLOPT_PROGRESSFUNCTION, progress_callback);
        curl_easy_setopt(curl, CURLOPT_PROGRESSDATA, NULL);

        res = curl_easy_perform(curl);
        if(res!= CURLE_OK)
        {
            printf("FTP transfer failed: %s\n", curl_easy_strerror(res));
        }
        else
        {
            printf("FTP transfer completed successfully.\n");
        }

        fclose(fp);
        curl_easy_cleanup(curl);
    }

    curl_global_cleanup();

    return 0;
}