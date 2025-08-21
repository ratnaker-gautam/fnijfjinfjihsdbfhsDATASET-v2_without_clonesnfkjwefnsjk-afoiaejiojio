//Falcon-180B DATASET v1.0 Category: Website Uptime Monitor ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <curl/curl.h>
#include <time.h>
#include <sys/time.h>

#define MAX_URL_LEN 1024
#define MAX_EMAIL_LEN 1024
#define MAX_SUBJECT_LEN 2048
#define MAX_MESSAGE_LEN 4096
#define CHECK_INTERVAL 60 // seconds

// Function prototypes
size_t WriteCallback(void *contents, size_t size, size_t nmemb, void *userp);
int CheckWebsite(char *url);
void SendEmail(char *to, char *subject, char *message);

int main(void) {
    char url[MAX_URL_LEN] = "http://example.com";
    char to[MAX_EMAIL_LEN] = "admin@example.com";
    char subject[MAX_SUBJECT_LEN] = "Website is down";
    char message[MAX_MESSAGE_LEN] = "The website is currently down. Please check it as soon as possible.";

    while (1) {
        int result = CheckWebsite(url);
        if (result == 0) {
            SendEmail(to, subject, message);
        }
        sleep(CHECK_INTERVAL);
    }

    return 0;
}

size_t WriteCallback(void *contents, size_t size, size_t nmemb, void *userp) {
    return size * nmemb;
}

int CheckWebsite(char *url) {
    CURL *curl;
    CURLcode res;
    char readBuffer[4096];

    curl_global_init(CURL_GLOBAL_DEFAULT);
    curl = curl_easy_init();

    if (curl) {
        curl_easy_setopt(curl, CURLOPT_URL, url);
        curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, WriteCallback);
        curl_easy_setopt(curl, CURLOPT_WRITEDATA, &readBuffer);
        res = curl_easy_perform(curl);
        curl_easy_cleanup(curl);

        if (res!= CURLE_OK) {
            return 0;
        } else {
            return 1;
        }
    } else {
        return 0;
    }
}

void SendEmail(char *to, char *subject, char *message) {
    FILE *fp;
    char command[2048];

    sprintf(command, "echo \"%s\" | mail -s \"%s\" %s", message, subject, to);
    fp = popen(command, "r");
    pclose(fp);
}