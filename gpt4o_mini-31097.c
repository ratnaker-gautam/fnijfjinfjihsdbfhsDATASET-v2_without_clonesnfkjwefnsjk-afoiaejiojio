//GPT-4o-mini DATASET v1.0 Category: Wireless Network Scanner ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define LINE_SIZE 256
#define NETWORK_COUNT 10 // You can change it as needed

void trim_newline(char *str) {
    char *pos;
    if ((pos = strchr(str, '\n')) != NULL) {
        *pos = '\0';
    }
}

void scan_networks() {
    printf("🌐 Scanning for wireless networks...\n");

    // Run iwlist command to get wireless information
    FILE *fp;
    char command[LINE_SIZE];
    snprintf(command, sizeof(command), "iwlist scan | grep 'ESSID\\|Quality'");

    // Use popen to execute the command
    fp = popen(command, "r");
    if (fp == NULL) {
        fprintf(stderr, "Failed to run iwlist command\n");
        exit(1);
    }

    char buffer[LINE_SIZE];
    int count = 0;

    // Read and display each line of output
    printf("📡 Found Networks:\n");
    while (fgets(buffer, sizeof(buffer), fp) != NULL && count < NETWORK_COUNT) {
        trim_newline(buffer);
        printf("  %d. %s\n", count + 1, buffer);
        count++;
    }

    if (count == 0) {
        printf("😢 No wireless networks found. Please make sure your WiFi is turned on!\n");
    } else {
        printf("🎉 Total Networks Found: %d\n", count);
    }

    // Close the file pointer
    pclose(fp);
}

int main() {
    printf("✨ Welcome to the Wireless Network Scanner! ✨\n");
    printf("This program will scan for available wireless networks around you. Let's get started! 🎈\n\n");

    scan_networks();

    printf("\nThank you for using the Wireless Network Scanner! 🌈\n");
    printf("Happy browsing! 🎉 Don't forget to stay connected! 💖\n");

    return 0;
}