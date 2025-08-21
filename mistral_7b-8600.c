//MISTRAL-7B DATASET v1.0 Category: Network Ping Test ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>

#define SERVER_IP "192.168.1.1" // Replace with your server IP address!
#define BUFFER_SIZE 1024

int main() {
    int sockfd, status;
    char send_buf[BUFFER_SIZE];
    char receive_buf[BUFFER_SIZE];
    struct sockaddr_in server_addr;

    printf("\n**************************************************\n");
    printf("** Welcome to the Super Cool Ping Test Program!! **\n");
    printf("** Prepare to be amazed as we test network connectivity! **\n");
    printf("**************************************************\n\n");

    // Initialize socket
    if ((sockfd = socket(AF_INET, SOCK_DGRAM, IPPROTO_UDP)) < 0) {
        perror("socket");
        exit(EXIT_FAILURE);
    }

    // Set up server address
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    inet_pton(AF_INET, SERVER_IP, &server_addr.sin_addr);
    server_addr.sin_port = htons(53); // Choose any port number you like!

    // Send ICMP echo request
    const char *echo = "\x08\x00\x27\x01\x00\x53\x53\x53\x53\x53\x53\x53\x53\x53\x53\x53\x53\x53\x08\x00";
    sendto(sockfd, echo, strlen(echo), 0, (struct sockaddr *)&server_addr, sizeof(server_addr));

    // Receive ICMP echo reply
    ssize_t len = recvfrom(sockfd, receive_buf, BUFFER_SIZE, 0, NULL, NULL);

    if (len > 0) {
        printf("\n***** Response received! *****\n");
        printf("Response data: %s\n", receive_buf);
        status = 0;
    } else {
        perror("recvfrom");
        printf("\n***** Failed to receive response! *****\n");
        status = -1;
    }

    close(sockfd);
    printf("\nTest completed with status: %d\n", status);
    return 0;
}