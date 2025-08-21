//GPT-4o-mini DATASET v1.0 Category: Wi-Fi Signal Strength Analyzer ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <netinet/in.h>
#include <errno.h>

#define MAX_AP 10
#define BUFFER_SIZE 256

typedef struct {
    char ssid[32];
    int signal_strength;
} AccessPoint;

void printAccessPoint(AccessPoint ap, int index) {
    printf("Access Point %d:\n", index + 1);
    printf("SSID: %s\n", ap.ssid);
    printf("Signal Strength: %d dBm\n", ap.signal_strength);
    printf("--------------------------\n");
}

void sortAccessPoints(AccessPoint aps[], int count) {
    for(int i = 0; i < count - 1; i++) {
        for(int j = 0; j < count - i - 1; j++) {
            if(aps[j].signal_strength < aps[j + 1].signal_strength) {
                AccessPoint temp = aps[j];
                aps[j] = aps[j + 1];
                aps[j + 1] = temp;
            }
        }
    }
}

void scanWiFiNetworks(AccessPoint aps[], int *count) {
    // This would normally involve system commands and parsing.
    // For the purpose of this happy example, we are simulating access points!
    
    strcpy(aps[0].ssid, "HappyHome");
    aps[0].signal_strength = -30;

    strcpy(aps[1].ssid, "JoyfulWork");
    aps[1].signal_strength = -45;

    strcpy(aps[2].ssid, "CharmingCafe");
    aps[2].signal_strength = -70;

    strcpy(aps[3].ssid, "SunnyPark");
    aps[3].signal_strength = -60;

    *count = 4; // Simulating 4 detected APs
}

void displayWelcomeMessage() {
    printf("==================================\n");
    printf("       Wi-Fi Signal Strength      \n");
    printf("          Analyzer Program        \n");
    printf("==================================\n");
    printf("Let's find the happiest connections!\n");
}

int main() {
    AccessPoint aps[MAX_AP];
    int ap_count = 0;

    displayWelcomeMessage();
    sleep(1); // A little pause for excitement!

    scanWiFiNetworks(aps, &ap_count);
    sortAccessPoints(aps, ap_count);

    printf("Happy Wi-Fi Scan Results:\n");
    printf("==========================\n");

    for(int i = 0; i < ap_count; i++) {
        printAccessPoint(aps[i], i);
    }

    printf("Find your favorite AP and connect to a happy day!\n");
    printf("==============================================\n");
    printf("Thank you for using the Wi-Fi Signal Strength Analyzer!\n");

    return 0;
}