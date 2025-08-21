//Falcon-180B DATASET v1.0 Category: Internet Speed Test Application ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <curl/curl.h>

#define SERVER_URL "http://www.speedtest.net/speedtest.php"
#define UPLOAD_FILE "upload.txt"
#define DOWNLOAD_FILE "download.txt"

static size_t WriteCallback(void *contents, size_t size, size_t nmemb, void *userp)
{
    FILE *file = (FILE *)userp;
    return fwrite(contents, size, nmemb, file);
}

int main(int argc, char *argv[])
{
    CURL *curl;
    FILE *uploadFile, *downloadFile;
    CURLcode res;

    curl_global_init(CURL_GLOBAL_DEFAULT);

    curl = curl_easy_init();
    if (curl) {
        uploadFile = fopen(UPLOAD_FILE, "wb");
        downloadFile = fopen(DOWNLOAD_FILE, "wb");

        struct curl_slist *headers = NULL;
        headers = curl_slist_append(headers, "Expect:");

        curl_easy_setopt(curl, CURLOPT_URL, SERVER_URL);
        curl_easy_setopt(curl, CURLOPT_CUSTOMREQUEST, "POST");
        curl_easy_setopt(curl, CURLOPT_HTTPHEADER, headers);
        curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, WriteCallback);
        curl_easy_setopt(curl, CURLOPT_WRITEDATA, uploadFile);

        res = curl_easy_perform(curl);
        if (res!= CURLE_OK)
            fprintf(stderr, "curl_easy_perform() failed: %s\n",
                    curl_easy_strerror(res));

        curl_easy_cleanup(curl);

        fclose(uploadFile);
        fclose(downloadFile);
    }

    curl_global_cleanup();

    return 0;
}