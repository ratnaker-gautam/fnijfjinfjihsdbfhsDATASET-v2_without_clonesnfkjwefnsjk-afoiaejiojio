//GEMINI-pro DATASET v1.0 Category: Intrusion detection system ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <signal.h>

// Function to handle the signal
void signal_handler(int signum) {
    printf("Caught signal %d\n", signum);
    exit(0);
}

int main() {
    // Register the signal handler
    signal(SIGINT, signal_handler);

    // Create a socket
    int sockfd = socket(AF_INET, SOCK_DGRAM, 0);
    if (sockfd < 0) {
        perror("socket");
        exit(1);
    }

    // Bind the socket to an address
    struct sockaddr_in addr;
    addr.sin_family = AF_INET;
    addr.sin_port = htons(5000);
    addr.sin_addr.s_addr = htonl(INADDR_ANY);
    if (bind(sockfd, (struct sockaddr *) &addr, sizeof(addr)) < 0) {
        perror("bind");
        exit(1);
    }

    // Main loop
    while (1) {
        // Receive data from the socket
        char buffer[1024];
        int n = recvfrom(sockfd, buffer, sizeof(buffer), 0, NULL, NULL);
        if (n < 0) {
            perror("recvfrom");
            continue;
        }

        // Parse the data
        char *ip = strtok(buffer, " ");
        char *port = strtok(NULL, " ");
        char *payload = strtok(NULL, "\n");

        // Check if the data is valid
        if (ip == NULL || port == NULL || payload == NULL) {
            continue;
        }

        // Check if the IP address is blacklisted
        FILE *fp = fopen("blacklist.txt", "r");
        if (fp == NULL) {
            perror("fopen");
            continue;
        }

        int found = 0;
        char line[1024];
        while (fgets(line, sizeof(line), fp) != NULL) {
            if (strstr(ip, line) != NULL) {
                found = 1;
                break;
            }
        }

        fclose(fp);

        // If the IP address is blacklisted, send an alert
        if (found) {
            printf("Alert: Intrusion attempt from %s:%s with payload %s\n", ip, port, payload);
        }
    }

    // Close the socket
    close(sockfd);

    return 0;
}