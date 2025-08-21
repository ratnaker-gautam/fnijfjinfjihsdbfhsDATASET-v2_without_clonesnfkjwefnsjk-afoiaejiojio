//GPT-4o-mini DATASET v1.0 Category: Wireless Network Scanner ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <netdb.h>
#include <ifaddrs.h>
#include <ctype.h>
#include <stdbool.h>

// Drifting through the ether, we assemble our whims
#define MAX_BUFF 1024
#define MAX_APS 256

// The hollow songs of wireless networks
typedef struct {
    char ssid[32];   // The ethereal name of the connection
    char bssid[18];  // A ghostly apparition in MAC format
    int signal_strength; // The fullness of its voice, in dBm
} Network;

Network networks[MAX_APS];
int network_count = 0;

// The act of casting a fishing net into the digital abyss
void scan_networks() {
    FILE *fp;
    char command[MAX_BUFF];

    // Invoke the birds to sing their wireless songs
    snprintf(command, sizeof(command), "iwlist wlan0 scan");

    // Open a pipe to the wondrous realm of shell commands
    if ((fp = popen(command, "r")) == NULL) {
        printf("The winds whisper secrets, but I cannot hear them.\n");
        return;
    }

    char buffer[MAX_BUFF];
    // The collected murmurs of the frequencies
    while (fgets(buffer, sizeof(buffer), fp) != NULL) {
        if (strstr(buffer, "ESSID:")) {
            // A new identity revealed
            sscanf(buffer, "            ESSID:\"%[^\"]\"", networks[network_count].ssid);
        } else if (strstr(buffer, "Address:")) {
            // A skeleton rises from the deep
            sscanf(buffer, "          Address: %s", networks[network_count].bssid);
        } else if (strstr(buffer, "Signal level=")) {
            // The intensity of the cosmic smoke
            sscanf(buffer, "          Signal level=%d", &networks[network_count].signal_strength);
            network_count++;
        }
    }
    // The great party of the forgotten ends here
    pclose(fp);
}

// Unraveling the tapestry of existence
void print_networks() {
    printf("\nA Wanderer's Guide to Wireless Spirits:\n");
    printf("---------------------------------------\n");
    for (int i = 0; i < network_count; i++) {
        printf("SSID: %s\n", networks[i].ssid);
        printf("BSSID: %s\n", networks[i].bssid);
        printf("Signal Strength: %d dBm\n", networks[i].signal_strength);
        printf("---------------------------------------\n");
    }
}

// The echoing void seeks inquiries
void await_inquiries() {
    char input[16];
    while (true) {
        printf("A question? (type 'exit' to fade away): ");
        fgets(input, sizeof(input), stdin);
        if (strncmp(input, "exit", 4) == 0) {
            printf("And thus, we return to the silence of the void.\n");
            break;
        } else {
            printf("The query echoes, but the answer is lost in time...\n");
        }
    }
}

// Enter the realm of endless possibilities
int main() {
    scan_networks();
    print_networks();
    await_inquiries();
    return 0;
}