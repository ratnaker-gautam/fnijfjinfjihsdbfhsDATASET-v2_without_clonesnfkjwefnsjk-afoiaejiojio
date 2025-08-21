//MISTRAL-7B DATASET v1.0 Category: Wi-Fi Signal Strength Analyzer ; Style: Dennis Ritchie
#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <unistd.h>

#define WIFI_INTERFACE "wlan0"
#define BUF_SIZE 1024

void scan_wifi(char *interface) {
    int fd = open("/sbin/iwconfig", O_RDONLY);
    if (fd < 0) {
        perror("Error opening iwconfig binary");
        exit(EXIT_FAILURE);
    }

    char buffer[BUF_SIZE];
    int len = read(fd, buffer, BUF_SIZE);
    if (len < 0) {
        perror("Error reading iwconfig output");
        exit(EXIT_FAILURE);
    }

    close(fd);

    char *output = strstr(buffer, interface);
    if (!output) {
        printf("Interface not found\n");
        exit(EXIT_FAILURE);
    }

    char *signal_str = strstr(output, "Signal level: ");
    if (!signal_str) {
        printf("Could not parse signal level\n");
        exit(EXIT_FAILURE);
    }

    signal_str += 15;
    int signal = 0;
    for (int i = 0; i < 3; i++) {
        signal = signal * 10 + (isdigit(*signal_str++) ? (*signal_str - '0') : -1);
    }

    printf("Signal strength: %d dBm\n", signal);
}

int main() {
    scan_wifi(WIFI_INTERFACE);
    return EXIT_SUCCESS;
}