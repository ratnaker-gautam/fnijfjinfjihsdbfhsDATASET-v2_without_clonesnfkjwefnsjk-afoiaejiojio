//GEMINI-pro DATASET v1.0 Category: Wireless Network Scanner ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>

#define MAX_BUF 1024

void print_usage() {
    printf("Usage: wireless_network_scanner <interface>\n");
    printf("Example: wireless_network_scanner wlan0\n");
    exit(EXIT_FAILURE);
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        print_usage();
    }

    char *iface = argv[1];
    char buf[MAX_BUF];
    struct sockaddr_in addr;
    int sockfd, n;

    // Create a raw socket for sending and receiving packets
    sockfd = socket(AF_INET, SOCK_RAW, htons(0));
    if (sockfd == -1) {
        perror("socket");
        exit(EXIT_FAILURE);
    }

    // Set the socket options
    struct timeval timeout = {1, 0};
    setsockopt(sockfd, SOL_SOCKET, SO_RCVTIMEO, &timeout, sizeof(timeout));

    // Bind the socket to the specified interface
    addr.sin_family = AF_INET;
    addr.sin_addr.s_addr = inet_addr("0.0.0.0");
    if (bind(sockfd, (struct sockaddr *) &addr, sizeof(addr)) == -1) {
        perror("bind");
        exit(EXIT_FAILURE);
    }

    // Send a broadcast probe request packet
    char probe_request[] = {
        0x80, 0x00, // Type: Management (Probe Request)
        0x00, 0x00, // Flags: No protection
        0x00, 0x00, 0x00, 0x00, // Duration: 0 microseconds
        0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, // Destination MAC: Broadcast
        0x00, 0x00, 0x00, 0x00, 0x00, 0x00, // Source MAC: All zeros
        0x00, 0x00, // Sequence number: 0
        0x00, 0x00, // Transaction identifier: 0
        0x08, 0x02, // Supported rates: 1, 2, 5.5, 11, 6, 12, 24, 48, 96, 108, 216, 240, 360, 480, 540 Mbps
        0x01, 0x04, // SSID: Length 1, Data 0
        0x00, // SSID: End
        0x01, 0x08, // Supported channels: 1, 6, 11
        0x06, 0x00, // Measurement pilot request: Enable
        0x01, 0x02, // Extended rate: 9, 18, 36, 54, 72, 108, 144, 180, 240, 270, 360, 540 Mbps
        0x32, 0x04, // HT capabilities: 20, 40 MHz
        0x24, 0x08, // Extended HT capabilities: 20, 40, 80, 160 MHz
        0x06, 0x00 // Measurement pilot request: Enable
    };

    if (sendto(sockfd, &probe_request, sizeof(probe_request), 0, (struct sockaddr *) &addr, sizeof(addr)) == -1) {
        perror("sendto");
        exit(EXIT_FAILURE);
    }

    // Receive and parse the responses
    while ((n = recvfrom(sockfd, buf, MAX_BUF, 0, NULL, NULL)) > 0) {
        // Check if the packet is a Probe Response
        if ((buf[0] & 0x80) == 0x80 && (buf[4] & 0x0b) == 0x05) {
            // Extract the ESSID from the packet
            int essid_len = buf[11];
            char *essid = malloc(essid_len + 1);
            memcpy(essid, buf + 12, essid_len);
            essid[essid_len] = '\0';

            // Extract the BSSID from the packet
            char bssid[18];
            snprintf(bssid, sizeof(bssid), "%02x:%02x:%02x:%02x:%02x:%02x", buf[16], buf[17], buf[18], buf[19], buf[20], buf[21]);

            // Extract the channel from the packet
            int channel = buf[27];

            // Print the network information
            printf("%s (%s) - Channel %d\n", essid, bssid, channel);

            // Free the memory
            free(essid);
        }
    }

    // Close the socket
    close(sockfd);

    return EXIT_SUCCESS;
}