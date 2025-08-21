//GPT-4o-mini DATASET v1.0 Category: Website Uptime Monitor ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <time.h>
#include <curl/curl.h>
#include <string.h>
#include <signal.h>

#define MAX_URLS 10
#define BUFFER_SIZE 2048

typedef struct {
    char url[BUFFER_SIZE];
    int response_code;
    time_t last_checked;
} UrlCheck;

UrlCheck url_checks[MAX_URLS];
int url_count = 0;
int rave_mode = 0;

void toggle_rave_mode(int signum) {
    rave_mode = !rave_mode;
    printf("\nRave mode %s\n", rave_mode ? "activated" : "deactivated");
}

void rainbow_melody() {
    printf("🎶 Dancing with the web, ephemeral and bright! 🎶\n");
}

void whimsically_attend_to_url(const char* url, int index) {
    CURL *curl;
    CURLcode res;
    int status;

    curl_global_init(CURL_GLOBAL_ALL);
    curl = curl_easy_init();
    
    if (curl) {
        curl_easy_setopt(curl, CURLOPT_URL, url);
        curl_easy_setopt(curl, CURLOPT_NOBODY, 1L);
        
        res = curl_easy_perform(curl);
        
        if (res == CURLE_OK) {
            curl_easy_getinfo(curl, CURLINFO_RESPONSE_CODE, &status);
            url_checks[index].response_code = status;
        } else {
            url_checks[index].response_code = -1;
        }

        curl_easy_cleanup(curl);
    }
    curl_global_cleanup();
    
    url_checks[index].last_checked = time(NULL);
}

void display_status() {
    printf("\n--- Current Uptime Status ---\n");
    for (int i = 0; i < url_count; i++) {
        char* status;
        if (url_checks[i].response_code == 200) {
            status = "Up";
        } else if (url_checks[i].response_code == -1) {
            status = "Error";
        } else {
            status = "Down";
        }
        printf("URL: %s | Status: %s | Response Code: %d | Last Checked: %s", 
               url_checks[i].url, 
               status, 
               url_checks[i].response_code, 
               ctime(&url_checks[i].last_checked));
    }
    printf("------------------------------\n");
}

void add_url(const char* url) {
    if (url_count < MAX_URLS) {
        strncpy(url_checks[url_count].url, url, BUFFER_SIZE);
        url_checks[url_count].response_code = 0;
        url_checks[url_count].last_checked = time(NULL);
        url_count++;
    } else {
        printf("Max URL limit reached!\n");
    }
}

int main() {
    signal(SIGUSR1, toggle_rave_mode);

    add_url("http://example.com");
    add_url("http://nonexistent123.com");
    add_url("http://google.com");
    add_url("http://openai.com");
    
    while (1) {
        for (int i = 0; i < url_count; i++) {
            whimsically_attend_to_url(url_checks[i].url, i);
            if (rave_mode) {
                rainbow_melody();
            }
        }
        
        display_status();
        printf("⏰ Snoozing for a surreal 5 seconds... 💤\n");
        sleep(5);
    }
    
    return 0;
}