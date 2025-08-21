//Falcon-180B DATASET v1.0 Category: Website Uptime Monitor ; Style: energetic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <curl/curl.h>
#include <time.h>

#define CHECK_INTERVAL 60 // Check every 60 seconds
#define TIMEOUT 10 // Timeout after 10 seconds

// Callback function for writing response data to a file
size_t WriteCallback(void *contents, size_t size, size_t nmemb, void *userp) {
    FILE *file = (FILE *)userp;
    return fwrite(contents, size, nmemb, file);
}

// Callback function for error handling
int ErrorCallback(CURL *curl, curl_infotype type, char *data, size_t size, void *userp) {
    if (type == CURLINFO_STRING) {
        fprintf(stderr, "Error: %s\n", data);
    } else {
        fprintf(stderr, "Error code: %d\n", size);
    }
    return 0;
}

// Function to check website uptime
int CheckWebsite(char *url) {
    CURL *curl;
    FILE *file;
    CURLcode res;

    curl_global_init(CURL_GLOBAL_DEFAULT);
    curl = curl_easy_init();

    if (curl) {
        file = fopen("response.txt", "wb");
        if (file) {
            curl_easy_setopt(curl, CURLOPT_URL, url);
            curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, WriteCallback);
            curl_easy_setopt(curl, CURLOPT_WRITEDATA, file);
            curl_easy_setopt(curl, CURLOPT_TIMEOUT, TIMEOUT);
            res = curl_easy_perform(curl);

            if (res!= CURLE_OK) {
                fprintf(stderr, "Error: %s\n", curl_easy_strerror(res));
            }

            fclose(file);
        }

        curl_easy_cleanup(curl);
    }

    curl_global_cleanup();

    return res;
}

// Main function
int main() {
    char url[100] = "https://www.example.com";
    int status;

    while (1) {
        time_t now = time(NULL);
        struct tm *lt = localtime(&now);
        printf("Checking website uptime at %s\n", asctime(lt));

        status = CheckWebsite(url);

        if (status!= CURLE_OK) {
            printf("Website is down\n");
        } else {
            printf("Website is up\n");
        }

        sleep(CHECK_INTERVAL);
    }

    return 0;
}