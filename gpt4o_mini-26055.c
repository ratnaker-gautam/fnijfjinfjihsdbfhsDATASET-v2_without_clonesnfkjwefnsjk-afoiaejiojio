//GPT-4o-mini DATASET v1.0 Category: Website Uptime Monitor ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <time.h>

#define BUFFER_SIZE 256
#define URL_LENGTH 100
#define MAX_ATTEMPTS 5

typedef struct {
    char url[URL_LENGTH];
    int status;
} Monitor;

void delay(int seconds) {
    sleep(seconds);
}

int check_url(const char* url) {
    char command[BUFFER_SIZE];
    snprintf(command, sizeof(command), "curl -Is %s | head -n 1", url);
    FILE *fp = popen(command, "r");
    if (fp == NULL) {
        return -1; // the curl command failed
    }

    char response[BUFFER_SIZE];
    if (fgets(response, sizeof(response), fp) != NULL) {
        pclose(fp);
        // Check for HTTP status
        if (strstr(response, "200 OK") != NULL) {
            return 1; // The URL is up
        } else {
            return 0; // The URL is down
        }
    }
    
    pclose(fp);
    return -1; // Unknown result
}

void monitor_website(Monitor* monitor) {
    int attempts = 0;
    while (attempts < MAX_ATTEMPTS) {
        monitor->status = check_url(monitor->url);
        
        if (monitor->status == 1) {
            printf("Oh dear Juliet! The website %s doth bloom anew in this fair morn!\n", monitor->url);
        } else if (monitor->status == 0) {
            printf("Alas! The website %s doth lie slain, hidden from the digital realm!\n", monitor->url);
        } else {
            printf("Hark! The spirits whisper; the fate of %s is unknown!\n", monitor->url);
        }
        
        attempts++;
        delay(5);
    }
}

int main() {
    Monitor website_monitor;

    printf("Enter the URL of the website to monitor (e.g., http://example.com):\n");
    fgets(website_monitor.url, sizeof(website_monitor.url), stdin);
    website_monitor.url[strcspn(website_monitor.url, "\n")] = '\0'; // remove newline

    printf("Oh, fair friend! We shall keep watch over %s with great diligence.\n", website_monitor.url);
    monitor_website(&website_monitor);

    printf("So ends our watch; may the night bring peace to the digital boughs!\n");
    return 0;
}