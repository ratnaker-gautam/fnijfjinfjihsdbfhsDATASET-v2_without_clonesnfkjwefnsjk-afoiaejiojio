//Falcon-180B DATASET v1.0 Category: Internet Speed Test Application ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <curl/curl.h>

#define SPEEDTEST_URL "http://speedtest.net/speedtest.php"

struct SpeedTestResult {
    double download_speed;
    double upload_speed;
    double ping;
};

size_t WriteCallback(void *contents, size_t size, size_t nmemb, void *userp)
{
    ((char*)userp)[(size*nmemb)-1] = 0;
    return size * nmemb;
}

int main()
{
    CURL *curl;
    CURLcode res;
    char readBuffer[5000];
    struct SpeedTestResult result;

    curl_global_init(CURL_GLOBAL_DEFAULT);
    curl = curl_easy_init();

    if(curl) {
        sprintf(readBuffer, "GET %s HTTP/1.1\r\nHost: %s\r\nConnection: Close\r\n\r\n", SPEEDTEST_URL, SPEEDTEST_URL);
        curl_easy_setopt(curl, CURLOPT_URL, SPEEDTEST_URL);
        curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, WriteCallback);
        curl_easy_setopt(curl, CURLOPT_WRITEDATA, &readBuffer);
        curl_easy_setopt(curl, CURLOPT_CUSTOMREQUEST, readBuffer);
        res = curl_easy_perform(curl);

        if(res == CURLE_OK) {
            // Parse response to extract download, upload speeds and ping
            char *token = strtok(readBuffer, "\n");
            while (token!= NULL) {
                if (strstr(token, "Download Speed")) {
                    sscanf(token, "Download Speed: %lf", &result.download_speed);
                } else if (strstr(token, "Upload Speed")) {
                    sscanf(token, "Upload Speed: %lf", &result.upload_speed);
                } else if (strstr(token, "Ping")) {
                    sscanf(token, "Ping: %lf", &result.ping);
                }
                token = strtok(NULL, "\n");
            }

            printf("Download Speed: %.2lf Mbps\n", result.download_speed/1000000);
            printf("Upload Speed: %.2lf Mbps\n", result.upload_speed/1000000);
            printf("Ping: %.2lf ms\n", result.ping);
        } else {
            fprintf(stderr, "curl_easy_perform() failed: %s\n",
                    curl_easy_strerror(res));
        }

        curl_easy_cleanup(curl);
    }

    curl_global_cleanup();

    return 0;
}