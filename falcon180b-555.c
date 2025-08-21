//Falcon-180B DATASET v1.0 Category: Internet Speed Test Application ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <curl/curl.h>

#define SERVER_URL "http://speedtest.net"
#define UPLOAD_URL "http://speedtest.net/speedtest.php?test=upload"
#define DOWNLOAD_URL "http://speedtest.net/speedtest.php?test=download"

size_t WriteCallback(void *contents, size_t size, size_t nmemb, void *userp)
{
    ((char*)userp)[size * nmemb] = '\0';
    return size * nmemb;
}

int main()
{
    CURL *curl;
    CURLcode res;
    char readBuffer[4096];
    long responseCode;
    FILE *file;
    char *uploadUrl = UPLOAD_URL;
    char *downloadUrl = DOWNLOAD_URL;
    char *serverUrl = SERVER_URL;

    curl_global_init(CURL_GLOBAL_DEFAULT);
    curl = curl_easy_init();

    if(curl) {
        curl_easy_setopt(curl, CURLOPT_URL, serverUrl);
        res = curl_easy_perform(curl);
        if(res!= CURLE_OK) {
            fprintf(stderr, "curl_easy_perform() failed: %s\n",
                    curl_easy_strerror(res));
        } else {
            responseCode = 0;
            curl_easy_getinfo(curl, CURLINFO_RESPONSE_CODE, &responseCode);

            if(responseCode == 200) {
                // Download speed test
                curl_easy_setopt(curl, CURLOPT_URL, downloadUrl);
                curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, WriteCallback);
                curl_easy_setopt(curl, CURLOPT_WRITEDATA, readBuffer);
                res = curl_easy_perform(curl);

                if(res!= CURLE_OK) {
                    fprintf(stderr, "curl_easy_perform() failed: %s\n",
                            curl_easy_strerror(res));
                } else {
                    printf("Download Speed: %ld KB/s\n", responseCode);
                }

                // Upload speed test
                curl_easy_setopt(curl, CURLOPT_URL, uploadUrl);
                curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, WriteCallback);
                curl_easy_setopt(curl, CURLOPT_WRITEDATA, readBuffer);
                res = curl_easy_perform(curl);

                if(res!= CURLE_OK) {
                    fprintf(stderr, "curl_easy_perform() failed: %s\n",
                            curl_easy_strerror(res));
                } else {
                    printf("Upload Speed: %ld KB/s\n", responseCode);
                }
            }
        }
        curl_easy_cleanup(curl);
    }
    curl_global_cleanup();

    return 0;
}