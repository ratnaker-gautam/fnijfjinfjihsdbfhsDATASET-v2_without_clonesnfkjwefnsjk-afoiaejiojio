//GPT-4o-mini DATASET v1.0 Category: Wi-Fi Signal Strength Analyzer ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <linux/wireless.h>
#include <sys/ioctl.h>
#include <fcntl.h>

#define BUFFER_SIZE 1024
#define INTERFACE "wlan0"  // Change this to your wireless interface

// Function to get the signal strength
int get_signal_strength(const char *interface) {
    int sockfd;
    struct iwreq wrq;

    sockfd = socket(AF_INET, SOCK_DGRAM, 0);
    if (sockfd < 0) {
        perror("Socket creation failed");
        return -1;
    }

    memset(&wrq, 0, sizeof(struct iwreq));
    strcpy(wrq.ifr_name, interface);

    // Request the current signal level 
    if (ioctl(sockfd, SIOCGIWSTATS, &wrq) < 0) {
        perror("Failed to get signal strength");
        close(sockfd);
        return -1;
    }
    
    close(sockfd);
    return wrq.u.qual.level;  // Signal level in dBm
}

// Function to convert strength to percentage
int convert_to_percentage(int strength) {
    if (strength == 0) return 0;  // No signal
    return (strength + 100) / 2;  // Mapping signal dBm to percentage
}

// Function to display signal quality
void display_signal_quality(int signal_strength) {
    int percentage = convert_to_percentage(signal_strength);
    char *status;

    if (percentage >= 80) {
        status = "Excellent";
    } else if (percentage >= 60) {
        status = "Good";
    } else if (percentage >= 40) {
        status = "Fair";
    } else if (percentage >= 20) {
        status = "Weak";
    } else {
        status = "Very Weak";
    }

    printf("[Signal Quality] Strength: %d dBm | Percentage: %d%% (%s)\n", signal_strength, percentage, status);
}

// Main function
int main() {
    int signal_strength;
    printf("==== Wi-Fi Signal Strength Analyzer ====\n");

    while (1) {
        signal_strength = get_signal_strength(INTERFACE);
        if (signal_strength < 0) {
            fprintf(stderr, "Error retrieving signal strength\n");
            sleep(2);
            continue;
        }

        display_signal_quality(signal_strength);
        sleep(5);  // Delay for 5 seconds before re-checking
    }

    return 0;
}