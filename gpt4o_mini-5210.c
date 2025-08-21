//GPT-4o-mini DATASET v1.0 Category: Wi-Fi Signal Strength Analyzer ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

void clearScreen() {
    // Function to clear the console screen
    printf("\033[H\033[J");
}

void displayHeader() {
    // Function to display the header
    printf("===============================================\n");
    printf("         Wi-Fi Signal Strength Analyzer        \n");
    printf("===============================================\n");
}

void displaySignalStrength(const char* wifiInterface) {
    char command[100];
    char buffer[128];
    FILE* fp;

    // Crafting the command to get Wi-Fi signal strength
    snprintf(command, sizeof(command), "iwconfig %s | grep -i 'signal level'", wifiInterface);
    
    // Opening a pipe to read the command output
    fp = popen(command, "r");
    if (fp == NULL) {
        printf("Failed to run command\n");
        exit(1);
    }

    // Reading the output of the command
    while (fgets(buffer, sizeof(buffer)-1, fp) != NULL) {
        printf("Signal Strength: %s", buffer);
    }

    // Close the pipe
    pclose(fp);
}

void displayCurrentConnections() {
    char command[] = "nmcli -t -f active,ssid dev wifi | grep '^yes:'";

    printf("\nCurrent Wi-Fi Connections:\n");
    printf("---------------------------------\n");
    
    // Using a pipe to list the current Wi-Fi connections
    system(command);
}

void displayTips() {
    printf("\nSimple Tips to Improve Wi-Fi Signal:\n");
    printf("1. Move closer to the router.\n");
    printf("2. Remove barriers between your device and the router.\n");
    printf("3. Ensure the router's firmware is up-to-date.\n");
    printf("4. Consider using a Wi-Fi extender.\n");
    printf("===============================================\n");
}

int main() {
    char wifiInterface[20];
    
    // Start the program
    clearScreen();
    displayHeader();

    // Prompt user for the Wi-Fi interface
    printf("Enter your Wi-Fi interface (e.g., wlan0): ");
    fgets(wifiInterface, sizeof(wifiInterface), stdin);
    
    // Remove newline character from the input
    wifiInterface[strcspn(wifiInterface, "\n")] = 0;

    // Display signal strength
    displaySignalStrength(wifiInterface);

    // Show current Wi-Fi connections
    displayCurrentConnections();

    // Provide some tips for a better Wi-Fi experience
    displayTips();

    return 0;
}