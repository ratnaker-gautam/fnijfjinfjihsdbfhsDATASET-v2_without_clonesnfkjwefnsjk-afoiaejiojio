//Falcon-180B DATASET v1.0 Category: Internet Speed Test Application ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <curl/curl.h>
#include <sys/time.h>
#include <math.h>

#define SERVER_URL "http://speedtest.net/speedtest.php"
#define UPLOAD_FILE_NAME "upload.txt"
#define DOWNLOAD_FILE_NAME "download.txt"

#define KB 1024
#define MB (KB * KB)

struct SpeedTestResult {
    double downloadSpeed;
    double uploadSpeed;
};

size_t WriteCallback(void* contents, size_t size, size_t nmemb, void* userp) {
    FILE* file = (FILE*)userp;
    return fwrite(contents, size, nmemb, file);
}

void SpeedTestCallback(void* clientp, curl_off_t dltotal, curl_off_t dlnow, curl_off_t ultotal, curl_off_t ulnow) {
    struct SpeedTestResult* result = (struct SpeedTestResult*)clientp;
    double downloadSpeed = (double)dlnow / (double)dltotal * 100.0;
    double uploadSpeed = (double)ulnow / (double)ultotal * 100.0;
    result->downloadSpeed = downloadSpeed;
    result->uploadSpeed = uploadSpeed;
}

int main() {
    CURL* curl;
    FILE* uploadFile;
    FILE* downloadFile;
    char readBuffer[8192];
    struct SpeedTestResult result;

    curl_global_init(CURL_GLOBAL_DEFAULT);
    curl = curl_easy_init();

    if (curl) {
        uploadFile = fopen(UPLOAD_FILE_NAME, "wb");
        downloadFile = fopen(DOWNLOAD_FILE_NAME, "wb");

        curl_easy_setopt(curl, CURLOPT_URL, SERVER_URL);
        curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, WriteCallback);
        curl_easy_setopt(curl, CURLOPT_WRITEDATA, uploadFile);
        curl_easy_setopt(curl, CURLOPT_NOPROGRESS, 0L);
        curl_easy_setopt(curl, CURLOPT_PROGRESSFUNCTION, SpeedTestCallback);
        curl_easy_setopt(curl, CURLOPT_PROGRESSDATA, &result);

        curl_easy_perform(curl);

        fclose(uploadFile);
        fclose(downloadFile);

        printf("Download speed: %.2f Mbps\n", result.downloadSpeed);
        printf("Upload speed: %.2f Mbps\n", result.uploadSpeed);
    }

    curl_global_cleanup();
    return 0;
}