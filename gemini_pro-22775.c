//GEMINI-pro DATASET v1.0 Category: Wireless Network Scanner ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>

#include <arpa/inet.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netdb.h>

int main(void) {
    int sockfd, n;
    struct sockaddr_in servaddr;
    struct hostent *server;
    char sendline[1000], recvline[1000];

    system("clear");
    printf("Wireless Network Scanner v1.0\n");
    printf("-----------------------------\n");

    // Create a socket
    sockfd = socket(AF_INET, SOCK_DGRAM, 0);
    if (sockfd == -1) {
        perror("socket");
        exit(EXIT_FAILURE);
    }

    // Set the server address
    servaddr.sin_family = AF_INET;
    servaddr.sin_addr.s_addr = INADDR_BROADCAST;
    servaddr.sin_port = htons(10000);

    // Send a broadcast message
    strcpy(sendline, "DISCOVER_REQUEST");
    n = sendto(sockfd, sendline, strlen(sendline), 0, (struct sockaddr *) &servaddr, sizeof(servaddr));
    if (n == -1) {
        perror("sendto");
        exit(EXIT_FAILURE);
    }

    // Receive responses from access points
    while (1) {
        n = recvfrom(sockfd, recvline, 1000, 0, NULL, NULL);
        if (n == -1) {
            perror("recvfrom");
            exit(EXIT_FAILURE);
        }
        recvline[n] = '\0';

        // Parse the response
        char *ssid = strtok(recvline, ";");
        char *bssid = strtok(NULL, ";");
        char *channel = strtok(NULL, ";");
        char *security = strtok(NULL, ";");
        char *vendor = strtok(NULL, ";");

        // Print the results
        printf("SSID: %s\n", ssid);
        printf("BSSID: %s\n", bssid);
        printf("Channel: %s\n", channel);
        printf("Security: %s\n", security);
        printf("Vendor: %s\n\n", vendor);
    }

    // Close the socket
    close(sockfd);
    return 0;
}