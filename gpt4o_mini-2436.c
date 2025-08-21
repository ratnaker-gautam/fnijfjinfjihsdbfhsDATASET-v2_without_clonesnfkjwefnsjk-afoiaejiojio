//GPT-4o-mini DATASET v1.0 Category: Website Uptime Monitor ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <curl/curl.h>
#include <time.h>

#define MAX_URLS 100
#define URL_LENGTH 256
#define TIMEOUT 5
#define INTERVAL 10  // seconds
#define LOG_FILE "uptime_monitor.log"

typedef struct {
    char urls[MAX_URLS][URL_LENGTH];
    int urlCount;
} UrlList;

void logStatus(const char *url, int statusCode) {
    FILE *logFile = fopen(LOG_FILE, "a");
    if (logFile == NULL) {
        fprintf(stderr, "Error: Could not open log file for writing.\n");
        exit(EXIT_FAILURE);
    }
    
    time_t now = time(NULL);
    char* dt = ctime(&now);
    dt[strlen(dt) - 1] = '\0'; // Remove newline character
    
    fprintf(logFile, "[%s] URL: %s - Status Code: %d\n", dt, url, statusCode);
    fclose(logFile);
}

int checkUrl(const char *url) {
    CURL *curl;
    CURLcode res;

    curl = curl_easy_init();
    if(!curl) {
        fprintf(stderr, "Error: Failed to initialize CURL.\n");
        return -1;
    }

    curl_easy_setopt(curl, CURLOPT_URL, url);
    curl_easy_setopt(curl, CURLOPT_TIMEOUT, TIMEOUT);
    curl_easy_setopt(curl, CURLOPT_NOBODY, 1); // We just want the header
    res = curl_easy_perform(curl);

    long responseCode;
    curl_easy_getinfo(curl, CURLINFO_RESPONSE_CODE, &responseCode);

    curl_easy_cleanup(curl);

    if(res != CURLE_OK) {
        fprintf(stderr, "Error: Failed to fetch URL: %s - %s\n", url, curl_easy_strerror(res));
        return -1;
    }

    return responseCode;
}

void monitorUrls(UrlList *urlList) {
    while(1) {
        for (int i = 0; i < urlList->urlCount; i++) {
            int statusCode = checkUrl(urlList->urls[i]);
            if (statusCode != -1) {
                logStatus(urlList->urls[i], statusCode);
                if (statusCode != 200) {
                    fprintf(stderr, "Warning! URL %s returned status code: %d\n", urlList->urls[i], statusCode);
                }
            }
        }
        sleep(INTERVAL);
    }
}

void loadUrls(UrlList *urlList) {
    FILE *urlFile = fopen("urls.txt", "r");
    if (urlFile == NULL) {
        fprintf(stderr, "Error: Could not open urls.txt file.\n");
        exit(EXIT_FAILURE);
    }

    while (fgets(urlList->urls[urlList->urlCount], URL_LENGTH, urlFile) != NULL) {
        urlList->urls[urlList->urlCount][strcspn(urlList->urls[urlList->urlCount], "\n")] = '\0'; // Remove newline
        urlList->urlCount++;
        if (urlList->urlCount >= MAX_URLS) {
            fprintf(stderr, "Warning: Maximum URL count reached, truncating further entries.\n");
            break;
        }
    }

    fclose(urlFile);
}

int main() {
    UrlList urlList;
    urlList.urlCount = 0;

    loadUrls(&urlList);

    fprintf(stdout, "Starting URL Monitor...\n");
    fprintf(stdout, "Monitoring the following URLs:\n");
    for (int i = 0; i < urlList.urlCount; i++) {
        fprintf(stdout, "- %s\n", urlList.urls[i]);
    }

    monitorUrls(&urlList);

    return 0;
}