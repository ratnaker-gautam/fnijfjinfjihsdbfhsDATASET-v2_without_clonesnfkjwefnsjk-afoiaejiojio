//GPT-4o-mini DATASET v1.0 Category: Wi-Fi Signal Strength Analyzer ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define BUFFER_SIZE 1024

void get_wifi_signal_strength(const char *interface) {
    char command[BUFFER_SIZE];
    snprintf(command, sizeof(command), "iwlist %s scan | grep -E 'ESSID|Signal'", interface);
    
    FILE *fp = popen(command, "r");
    if (fp == NULL) {
        perror("Failed to run command");
        exit(EXIT_FAILURE);
    }

    char path[BUFFER_SIZE];
    printf("\n========= Wi-Fi Signal Strength Analyzer =========\n");
    printf("Scanning for networks on interface: %s\n", interface);
    printf("---------------------------------------------------\n");

    while (fgets(path, sizeof(path)-1, fp) != NULL) {
        printf("%s", path);
    }
    pclose(fp);
}

void display_menu() {
    printf("\nSelect an action below:\n");
    printf("1. Analyze Wi-Fi Signal Strength\n");
    printf("2. Exit\n");
    printf("Enter your choice: ");
}

int main() {
    char choice;
    char interface[20];

    printf("Enter your Wi-Fi interface (e.g., wlan0): ");
    scanf("%19s", interface);

    do {
        display_menu();
        choice = getchar(); // flush previous newline
        choice = getchar(); // read new choice

        switch (choice) {
            case '1':
                get_wifi_signal_strength(interface);
                break;
            case '2':
                printf("Exiting the program.\n");
                break;
            default:
                printf("Invalid choice! Please try again.\n");
                break;
        }
    } while (choice != '2');

    return 0;
}