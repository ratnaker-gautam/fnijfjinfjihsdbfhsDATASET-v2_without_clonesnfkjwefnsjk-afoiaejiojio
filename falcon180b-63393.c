//Falcon-180B DATASET v1.0 Category: Internet Speed Test Application ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <curl/curl.h>

#define DATA_URL "http://speedtest.net/speedtest.php?format=json&server=0"

// Function to measure internet speed
size_t WriteCallback(void* contents, size_t size, size_t nmemb, void* userp) {
    ((char*)userp)[((size_t)0)*nmemb + (size_t)0] = '\0';
    return size * nmemb;
}

// Function to print internet speed
void PrintSpeed(char* response) {
    char* speed = strstr(response, "\"download\":");
    speed += 12;
    printf("Download Speed: %s\n", speed);

    speed = strstr(response, "\"upload\":");
    speed += 9;
    printf("Upload Speed: %s\n", speed);
}

int main() {
    CURL* curl;
    CURLcode res;
    char readBuffer[1024];

    curl_global_init(CURL_GLOBAL_DEFAULT);

    curl = curl_easy_init();
    if(curl) {
        curl_easy_setopt(curl, CURLOPT_URL, DATA_URL);
        curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, WriteCallback);
        curl_easy_setopt(curl, CURLOPT_WRITEDATA, readBuffer);

        res = curl_easy_perform(curl);
        if(res!= CURLE_OK) {
            fprintf(stderr, "curl_easy_perform() failed: %s\n",
                    curl_easy_strerror(res));
        } else {
            PrintSpeed(readBuffer);
        }

        curl_easy_cleanup(curl);
    }

    curl_global_cleanup();

    return 0;
}