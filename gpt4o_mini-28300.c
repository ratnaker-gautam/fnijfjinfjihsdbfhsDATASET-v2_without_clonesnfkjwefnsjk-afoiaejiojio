//GPT-4o-mini DATASET v1.0 Category: Wi-Fi Signal Strength Analyzer ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <errno.h>
#include <stdbool.h>

#define MAX_BUF_SIZE 256
#define DEFAULT_WIFI_INTERFACE "wlan0"

void check_error(int result, const char *msg) {
    if (result < 0) {
        perror(msg);
        exit(EXIT_FAILURE);
    }
}

void display_signal_strength(const char *interface) {
    char command[MAX_BUF_SIZE];
    snprintf(command, sizeof(command), "nmcli -f IN-USE,SSID,SIGNAL dev wifi list --rescan yes");
    
    FILE *fp = popen(command, "r");
    check_error((fp == NULL) ? -1 : 0, "Failed to run command");

    char buffer[MAX_BUF_SIZE];

    printf("\n\nSignal Strength Analysis\n");
    printf("--------------------------\n");
    printf("Interface: %s\n", interface);
    printf("Current Wireless Networks:\n");
    printf("%-10s %-30s %s\n", "IN-USE", "SSID", "SIGNAL");

    while (fgets(buffer, sizeof(buffer) - 1, fp) != NULL) {
        printf("%s", buffer);
    }

    pclose(fp);
}

void analyze_signal_strength() {
    char input[MAX_BUF_SIZE];
    char interface[MAX_BUF_SIZE];

    while (true) {
        printf("\nEnter wireless interface (default: %s) or type 'exit' to quit: ", DEFAULT_WIFI_INTERFACE);
        if (fgets(input, sizeof(input), stdin) != NULL) {
            input[strcspn(input, "\n")] = 0;  // Remove trailing newline
            
            if (strcmp(input, "exit") == 0) {
                printf("Exiting the Wi-Fi Signal Strength Analyzer. Thank you!\n");
                break;
            }

            if (strlen(input) > 0) {
                strncpy(interface, input, sizeof(interface) - 1);
            } else {
                strncpy(interface, DEFAULT_WIFI_INTERFACE, sizeof(interface) - 1);
            }

            display_signal_strength(interface);
        }
    }
}

void welcome_message() {
    printf("==========================================\n");
    printf("     Welcome to the Wi-Fi Analyzer!      \n");
    printf("==========================================\n");
    printf("This program allows you to check the signal strength of available Wi-Fi networks.\n");
    printf("Simply enter the interface name or press Enter to use the default interface 'wlan0'.\n");
    printf("Type 'exit' when you wish to quit.\n");
}

int main(int argc, char *argv[]) {
    welcome_message();
    analyze_signal_strength();
    return EXIT_SUCCESS;
}