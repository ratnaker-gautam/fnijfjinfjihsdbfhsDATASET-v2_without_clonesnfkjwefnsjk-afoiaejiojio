//GPT-4o-mini DATASET v1.0 Category: Wi-Fi Signal Strength Analyzer ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <signal.h>
#include <errno.h>

#define MAX_SSID_LENGTH 32
#define MAX_SIGNAL_LENGTH 16
#define COMMAND_BUFFER_LEN 128

void handle_sigint(int sig) {
    printf("\nSignal caught, exiting...\n");
    exit(0);
}

void analyze_wifi_signal() {
    FILE *fp;
    char command[COMMAND_BUFFER_LEN];
    char buffer[COMMAND_BUFFER_LEN];
    
    strcpy(command, "nmcli -f SSID,SIGNAL dev wifi");
    
    fp = popen(command, "r");
    if (fp == NULL) {
        perror("Error opening pipe");
        return;
    }
    
    printf("Available Wi-Fi Networks and Their Signal Strength:\n");
    printf("-------------------------------------------------\n");
    printf("%-32s %s\n", "SSID", "Signal Strength (%)");
    
    while (fgets(buffer, sizeof(buffer), fp) != NULL) {
        char ssid[MAX_SSID_LENGTH];
        char signal[MAX_SIGNAL_LENGTH];
        
        // Parse the output
        sscanf(buffer, "%31s %15s", ssid, signal);
        
        // Display the SSID and Signal Strength
        printf("%-32s %s\n", ssid, signal);
    }
    
    if (pclose(fp) == -1) {
        perror("Error closing pipe");
    }
}

void display_instructions() {
    printf("Welcome to the Wi-Fi Signal Strength Analyzer!\n");
    printf("Press Ctrl+C to exit the program at any time.\n");
    printf("The program retrieves available Wi-Fi networks and their corresponding signal strengths.\n");
    printf("-------------------------------------------------\n");
}

int main() {
    // Handle interruption signals
    signal(SIGINT, handle_sigint);
    
    // Display instructions
    display_instructions();
    
    // Infinite loop to continuously analyze Wi-Fi signal
    while (1) {
        analyze_wifi_signal();
        printf("\nRefreshing in 5 seconds...\n");
        sleep(5); // Refresh the analysis every 5 seconds
    }
    
    return 0;
}