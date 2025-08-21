//Code Llama-13B DATASET v1.0 Category: Website Uptime Monitor ; Style: shocked
/*
 * Website Uptime Monitor
 *
 * This program uses the `system` function to execute a shell command to ping a website.
 * The output of the command is then parsed and the uptime is calculated.
 *
 * Usage:
 *   ./website_uptime_monitor <website_url>
 *
 * Example:
 *   ./website_uptime_monitor www.example.com
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define PING_CMD "ping -c 5 %s"
#define UPTIME_STR "time=%.1f ms"

int main(int argc, char *argv[]) {
    if (argc != 2) {
        printf("Usage: ./website_uptime_monitor <website_url>\n");
        return 1;
    }

    char *website_url = argv[1];
    char cmd[1024];
    sprintf(cmd, PING_CMD, website_url);

    FILE *fp = popen(cmd, "r");
    if (!fp) {
        perror("popen failed");
        return 1;
    }

    char line[1024];
    float uptime = 0;
    while (fgets(line, sizeof(line), fp) != NULL) {
        if (strstr(line, UPTIME_STR)) {
            sscanf(line, UPTIME_STR, &uptime);
            break;
        }
    }

    pclose(fp);

    if (uptime > 0) {
        printf("Website uptime: %.1f seconds\n", uptime);
    } else {
        printf("Website down\n");
    }

    return 0;
}