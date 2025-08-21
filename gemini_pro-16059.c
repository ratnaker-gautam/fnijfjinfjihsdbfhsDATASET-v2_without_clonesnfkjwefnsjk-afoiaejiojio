//GEMINI-pro DATASET v1.0 Category: Wireless Network Scanner ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>

// Welcome message
void welcome() {
    printf("****************************************************\n");
    printf("* Welcome to the Wireless Network Scanner! *\n");
    printf("* This program will scan for available Wi-Fi networks *\n");
    printf("****************************************************\n\n");
}

// Scan for Wi-Fi networks
void scan_networks() {
    // Create a socket
    int sock = socket(AF_INET, SOCK_DGRAM, 0);
    if (sock < 0) {
        perror("socket");
        exit(1);
    }

    // Set the broadcast option
    int broadcast = 1;
    if (setsockopt(sock, SOL_SOCKET, SO_BROADCAST, &broadcast, sizeof(broadcast)) < 0) {
        perror("setsockopt");
        exit(1);
    }

    // Set the destination address
    struct sockaddr_in addr;
    memset(&addr, 0, sizeof(addr));
    addr.sin_family = AF_INET;
    addr.sin_addr.s_addr = inet_addr("192.168.1.255");
    addr.sin_port = htons(9);

    // Send a broadcast message
    char message[] = "DISCOVER_ME";
    if (sendto(sock, message, strlen(message), 0, (struct sockaddr *) &addr, sizeof(addr)) < 0) {
        perror("sendto");
        exit(1);
    }

    // Receive responses from access points
    struct sockaddr_in from;
    socklen_t fromlen;
    char buffer[1024];
    while (1) {
        fromlen = sizeof(from);
        int recvlen = recvfrom(sock, buffer, sizeof(buffer), 0, (struct sockaddr *) &from, &fromlen);
        if (recvlen < 0) {
            perror("recvfrom");
            break;
        }

        // Parse the response
        char *ssid = strstr(buffer, "SSID:");
        if (ssid != NULL) {
            ssid += 5;
            printf("SSID: %s\n", ssid);
        }

        char *bssid = strstr(buffer, "BSSID:");
        if (bssid != NULL) {
            bssid += 6;
            printf("BSSID: %s\n", bssid);
        }

        char *channel = strstr(buffer, "CHANNEL:");
        if (channel != NULL) {
            channel += 8;
            printf("Channel: %s\n", channel);
        }

        printf("\n");
    }

    // Close the socket
    close(sock);
}

// Main function
int main() {
    // Welcome the user
    welcome();

    // Scan for Wi-Fi networks
    scan_networks();

    return 0;
}