//GPT-4o-mini DATASET v1.0 Category: Wireless Network Scanner ; Style: recursive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <signal.h>
#include <dirent.h>
#include <errno.h>

#define CMD_SCAN "nmcli -t -f SSID,SIGNAL dev wifi"

void display_networks(char *buffer, int index) {
    if (buffer[index] == '\0') return;
    
    char *line = strtok(buffer + index, "\n");
    if (line != NULL) {
        printf("Network: %s\n", line);
        display_networks(buffer, index + strlen(line) + 1);
    }
}

void scan_networks() {
    printf("Scanning for wireless networks...\n");
    FILE *fp;
    char buffer[1024];

    // Open the command for reading
    if ((fp = popen(CMD_SCAN, "r")) == NULL) {
        perror("Failed to run command");
        exit(1);
    }

    // Read the output a line at a time
    fread(buffer, sizeof(char), sizeof(buffer), fp);

    // Close the command
    if (pclose(fp) == -1) {
        perror("Error closing command");
        exit(1);
    }

    display_networks(buffer, 0);
}

void handle_signal(int signal) {
    if (signal == SIGINT) {
        printf("\nScanning interrupted. Exiting...\n");
        exit(0);
    }
}

int main() {
    // Set up signal handler for graceful termination
    signal(SIGINT, handle_signal);

    while (1) {
        scan_networks();
        printf("\nScanning again in 10 seconds...\n");
        sleep(10);
    }

    return 0;
}