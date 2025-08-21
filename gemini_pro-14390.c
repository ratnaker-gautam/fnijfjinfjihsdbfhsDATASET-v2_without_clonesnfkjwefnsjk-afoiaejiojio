//GEMINI-pro DATASET v1.0 Category: Smart home automation ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

int main() {
    // Create a socket for communication with the smart home device.
    int sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd == -1) {
        perror("socket");
        exit(1);
    }

    // Specify the IP address and port of the smart home device.
    struct sockaddr_in addr;
    addr.sin_family = AF_INET;
    addr.sin_port = htons(8080);
    addr.sin_addr.s_addr = inet_addr("192.168.1.1");

    // Connect to the smart home device.
    if (connect(sockfd, (struct sockaddr *)&addr, sizeof(addr)) == -1) {
        perror("connect");
        exit(1);
    }

    // Send a command to the smart home device to turn on the lights.
    char *command = "on";
    if (send(sockfd, command, strlen(command), 0) == -1) {
        perror("send");
        exit(1);
    }

    // Receive a response from the smart home device.
    char buffer[1024];
    if (recv(sockfd, buffer, sizeof(buffer), 0) == -1) {
        perror("recv");
        exit(1);
    }

    // Print the response from the smart home device.
    printf("%s\n", buffer);

    // Close the socket.
    close(sockfd);

    return 0;
}