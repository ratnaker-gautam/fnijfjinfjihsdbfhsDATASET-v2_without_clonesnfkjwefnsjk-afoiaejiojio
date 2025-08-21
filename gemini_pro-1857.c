//GEMINI-pro DATASET v1.0 Category: Website Uptime Monitor ; Style: configurable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define PING_TIMEOUT 2
#define MAX_ATTEMPTS 3

typedef struct {
    char *url;
    int port;
    int interval;
    int attempts;
    time_t last_ping;
} website;

int ping(website *site) {
    char command[100];
    sprintf(command, "ping -c 1 -W %d %s:%d", PING_TIMEOUT, site->url, site->port);

    FILE *fp = popen(command, "r");
    if (fp == NULL) {
        return -1;
    }

    char buffer[1024];
    while (fgets(buffer, sizeof(buffer), fp) != NULL) {
        if (strstr(buffer, "1 packets transmitted, 1 received, 0% packet loss")) {
            return 0;
        }
    }

    pclose(fp);
    return -1;
}

void monitor(website *site) {
    time_t now = time(NULL);

    if (difftime(now, site->last_ping) >= site->interval) {
        int status = ping(site);
        site->last_ping = now;
        site->attempts = (status == 0) ? 0 : site->attempts + 1;

        if (site->attempts >= MAX_ATTEMPTS) {
            printf("%s is down!\n", site->url);
        }
    }
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Usage: %s <config file>\n", argv[0]);
        return 1;
    }

    FILE *fp = fopen(argv[1], "r");
    if (fp == NULL) {
        printf("Error opening config file: %s\n", argv[1]);
        return 1;
    }

    char line[1024];
    while (fgets(line, sizeof(line), fp) != NULL) {
        char *url = strtok(line, ":");
        char *port = strtok(NULL, ":");
        char *interval = strtok(NULL, ":");

        if (url != NULL && port != NULL && interval != NULL) {
            website site;
            site.url = strdup(url);
            site.port = atoi(port);
            site.interval = atoi(interval);
            site.attempts = 0;
            site.last_ping = 0;

            while (1) {
                monitor(&site);
                sleep(1);
            }
        }
    }

    fclose(fp);
    return 0;
}