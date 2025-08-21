//GEMINI-pro DATASET v1.0 Category: Network Ping Test ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <netinet/in.h>
#include <unistd.h>
#include <time.h>

int main() {
    // Initialize variables
    char *hostname = "google.com";  // Change to the hostname you want to ping
    int sockfd;
    struct sockaddr_in servaddr;
    
    // Cheerful greeting
    printf("Ready to ping %s! Hold on tight, it's going to be a wild ride!\n", hostname);

    // Create a socket
    if ((sockfd = socket(AF_INET, SOCK_DGRAM, 0)) < 0) {
        perror("socket creation failed");
        exit(EXIT_FAILURE);
    }

    // Set the server address
    memset(&servaddr, 0, sizeof(servaddr));
    servaddr.sin_family = AF_INET;
    servaddr.sin_port = htons(80);  // Change to the port you want to ping
    if (inet_pton(AF_INET, hostname, &servaddr.sin_addr) <= 0) {
        perror("invalid address");
        exit(EXIT_FAILURE);
    }

    // Prepare the ping packet
    char packet[1024];
    memset(packet, 0, sizeof(packet));
    struct timeval tv;
    gettimeofday(&tv, NULL);
    memcpy(packet, &tv.tv_sec, sizeof(tv.tv_sec));
    memcpy(packet + sizeof(tv.tv_sec), &tv.tv_usec, sizeof(tv.tv_usec));

    // Send the ping packet
    if (sendto(sockfd, packet, sizeof(packet), 0, (struct sockaddr *)&servaddr, sizeof(servaddr)) < 0) {
        perror("packet sending failed");
        exit(EXIT_FAILURE);
    }

    // Receive the ping response
    struct sockaddr_in replyaddr;
    socklen_t replylen = sizeof(replyaddr);
    int nbytes;
    if ((nbytes = recvfrom(sockfd, packet, sizeof(packet), 0, (struct sockaddr *)&replyaddr, &replylen)) < 0) {
        perror("packet receiving failed");
        exit(EXIT_FAILURE);
    }

    // Check if the response is valid
    if (nbytes < sizeof(tv)) {
        printf("Invalid response received\n");
        exit(EXIT_FAILURE);
    }

    // Calculate ping time
    gettimeofday(&tv, NULL);
    struct timeval *recvtime = (struct timeval *)packet;
    long long pingtime = (tv.tv_sec - recvtime->tv_sec) * 1000 + (tv.tv_usec - recvtime->tv_usec) / 1000;

    // Print the ping results
    if (pingtime < 50) {
        printf("Ping success! It took only %lld ms to reach %s. Yahoo! 🏎💨\n", pingtime, hostname);
    } else if (pingtime < 100) {
        printf("Ping success! It took %lld ms to reach %s. Not too shabby! 🐌💨\n", pingtime, hostname);
    } else if (pingtime < 200) {
        printf("Ping success! It took %lld ms to reach %s. Meh, could be better. 🐢💨\n", pingtime, hostname);
    } else {
        printf("Ping success! It took %lld ms to reach %s. Yikes, that's slow! 🦥💨\n", pingtime, hostname);
    }

    // Close the socket
    close(sockfd);

    return 0;
}