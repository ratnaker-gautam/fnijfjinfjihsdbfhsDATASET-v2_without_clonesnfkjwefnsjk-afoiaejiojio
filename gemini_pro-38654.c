//GEMINI-pro DATASET v1.0 Category: Intrusion detection system ; Style: retro
// Behold, the Retro Intrusion Detection System (IDS)!

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Some 8-bit era terms for our IDS
#define ALERT              "**INTRUSION ALERT**"
#define UNKNOWN_HOST      "Unidentified vessel approaching!"
#define SUSPICIOUS_PACKET  "Suspicious data packet detected!"

// Our trusty Commodore 64-style memory
char memory[8192];

// Flags for our intrepid IDS
int alert_flag = 0; // Keep track of potential threats
int host_check_flag = 0; // Monitor incoming hosts
int packet_check_flag = 0; // Vigilance for suspicious packets

// Initialize our IDS with default parameters
void ids_init() {
    alert_flag = 0;
    host_check_flag = 1; // Enable host monitoring by default
    packet_check_flag = 1; // Enable packet monitoring by default
}

// Display an old-school ASCII computer graphic for visual flair
void show_display() {
    printf("  ______\n");
    printf(" /      \\\n");
    printf("/        \\\n");
    printf("|    IDS  |\n");
    printf("|________|  (c)\n\n");
}

// Check incoming host connections for potential threats
void check_hosts() {
    if (host_check_flag) { // Only check if enabled
        // Placeholder logic for host checking
        printf("-> Scanning for suspicious connections...\n");
        if (rand() % 2) { // Simulate random threat detection
            alert_flag = 1;
            printf(UNKNOWN_HOST "\n");
        }
    }
}

// Filter incoming data packets for malicious content
void check_packets() {
    if (packet_check_flag) { // Only check if enabled
        // Placeholder logic for packet checking
        printf("-> Analyzing data packets for anomalies...\n");
        if (rand() % 5) { // Simulate random threat detection
            alert_flag = 1;
            printf(SUSPICIOUS_PACKET "\n");
        }
    }
}

// Display an alert message if any threats are detected
void show_alert() {
    if (alert_flag) {
        printf("\n");
        printf("-----[ %s ]-----\n", ALERT);
        printf("System integrity compromised!\n");
    }
}

// Allow the user to configure the IDS settings
void configure_ids() {
    int choice;
    printf("IDS Configuration:\n");
    printf("1. Enable Host Monitoring\n");
    printf("2. Enable Packet Monitoring\n");
    printf("3. Exit Configuration\n");
    do {
        printf("Enter your choice (1-3): ");
        scanf("%d", &choice);
        switch (choice) {
            case 1:
                host_check_flag = 1;
                break;
            case 2:
                packet_check_flag = 1;
                break;
            case 3:
                break;
            default:
                printf("Invalid choice!\n");
        }
    } while (choice != 3);
    printf("\n");
}

// Our main IDS loop
int main() {
    int running = 1;
    show_display();
    ids_init();
    while (running) {
        printf("-> Monitoring system activity...\n");
        check_hosts();
        check_packets();
        show_alert();
        printf("-> Press [ENTER] to continue or 'q' to quit: ");
        char c;
        while ((c = getchar()) != '\n' && c != 'q'); // wait for user input
        if (c == 'q') {
            running = 0;
            printf("IDS terminated.\n");
        } else {
            printf("\n");
        }
    }
    return 0;
}