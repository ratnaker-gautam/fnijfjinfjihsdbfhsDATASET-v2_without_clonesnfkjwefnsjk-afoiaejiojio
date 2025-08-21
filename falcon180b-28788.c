//Falcon-180B DATASET v1.0 Category: Website Uptime Monitor ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <curl/curl.h>
#include <time.h>
#include <sys/stat.h>
#include <unistd.h>

#define LOG_FILE "monitor.log"
#define HOST_NAME "example.com"
#define SLEEP_SEC 60

CURL *curl;
FILE *log;

size_t WriteCallback(void *contents, size_t size, size_t nmemb, void *userp)
{
    return fwrite(contents, size, nmemb, (FILE *)userp);
}

int main()
{
    curl_global_init(CURL_GLOBAL_DEFAULT);
    curl = curl_easy_init();

    if (curl) {
        log = fopen(LOG_FILE, "a");
        if (!log) {
            printf("Error: failed to open log file.\n");
            exit(1);
        }

        while (1) {
            CURLcode res;
            char readBuffer[1024];

            time_t now = time(NULL);
            struct tm *tm = localtime(&now);
            char timeStr[80];
            strftime(timeStr, sizeof(timeStr), "%Y-%m-%d %H:%M:%S", tm);

            res = curl_easy_perform(curl);
            if (res!= CURLE_OK) {
                fprintf(log, "%s: %s\n", timeStr, curl_easy_strerror(res));
            }

            if (fgets(readBuffer, sizeof(readBuffer), log)!= NULL) {
                printf("%s", readBuffer);
            }

            fflush(log);
            fclose(log);
            log = fopen(LOG_FILE, "a");

            sleep(SLEEP_SEC);
        }

        curl_easy_cleanup(curl);
        curl_global_cleanup();
    }

    return 0;
}