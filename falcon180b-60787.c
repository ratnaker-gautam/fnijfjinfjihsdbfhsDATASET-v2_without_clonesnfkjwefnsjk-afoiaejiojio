//Falcon-180B DATASET v1.0 Category: Website Uptime Monitor ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <curl/curl.h>
#include <time.h>

#define WEBSITE_URL "http://example.com"
#define WEBSITE_TIMEOUT 10
#define CHECK_INTERVAL 60

int is_website_up(char *url, int timeout) {
    CURL *curl;
    CURLcode res;
    curl_global_init(CURL_GLOBAL_DEFAULT);
    curl = curl_easy_init();

    if (curl) {
        curl_easy_setopt(curl, CURLOPT_URL, url);
        curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, NULL);
        curl_easy_setopt(curl, CURLOPT_TIMEOUT, timeout);
        curl_easy_setopt(curl, CURLOPT_NOSIGNAL, 1L);
        res = curl_easy_perform(curl);
        curl_easy_cleanup(curl);
    }

    if (res == CURLE_OK) {
        return 1;
    } else {
        return 0;
    }
}

void send_notification(char *subject, char *message) {
    char *to = "you@example.com";
    char *headers = "From: noreply@example.com\r\n";
    FILE *mail;
    int len;

    mail = popen("echo -e \"$message\" | mailx -s \"$subject\" $to", "w");
    if (mail == NULL) {
        printf("Failed to send email.\n");
    } else {
        pclose(mail);
        printf("Email sent.\n");
    }
}

int main() {
    int website_status;
    time_t last_check_time;
    struct tm *last_check_tm;
    char last_check_str[32];
    time_t current_time;
    struct tm *current_tm;

    website_status = is_website_up(WEBSITE_URL, WEBSITE_TIMEOUT);
    if (website_status == 0) {
        send_notification("Website is down", "The website is currently down.");
    }

    last_check_time = time(NULL);
    last_check_tm = localtime(&last_check_time);
    strftime(last_check_str, sizeof(last_check_str), "%Y-%m-%d %H:%M:%S", last_check_tm);
    printf("Last check: %s\n", last_check_str);

    while (1) {
        sleep(CHECK_INTERVAL);
        current_time = time(NULL);
        current_tm = localtime(&current_time);
        website_status = is_website_up(WEBSITE_URL, WEBSITE_TIMEOUT);

        if (website_status == 0) {
            send_notification("Website is down", "The website is currently down.");
        } else if (website_status == 1 && last_check_time!= current_time) {
            send_notification("Website is up", "The website is back up.");
            last_check_time = current_time;
        }

        strftime(last_check_str, sizeof(last_check_str), "%Y-%m-%d %H:%M:%S", current_tm);
        printf("Last check: %s\n", last_check_str);
    }

    return 0;
}