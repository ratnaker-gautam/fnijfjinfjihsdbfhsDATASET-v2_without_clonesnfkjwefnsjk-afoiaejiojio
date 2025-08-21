//Falcon-180B DATASET v1.0 Category: Network Quality of Service (QoS) monitor ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <netinet/in.h>
#include <netinet/ip.h>
#include <netinet/udp.h>
#include <netinet/tcp.h>

#define BUFFER_SIZE 1024

int main() {
    int sockfd;
    struct sockaddr_in server_addr;
    char buffer[BUFFER_SIZE];
    int nbytes;
    int opt = 1;
    int qos_level = 5;
    int qos_dscp = 46;

    // Create socket
    sockfd = socket(AF_INET, SOCK_DGRAM, 0);
    if (sockfd < 0) {
        printf("Error creating socket\n");
        exit(1);
    }

    // Set socket options
    if (setsockopt(sockfd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt))) {
        printf("Error setting socket option\n");
        exit(1);
    }

    // Set QoS level
    if (setsockopt(sockfd, SOL_SOCKET, SO_PRIORITY, &qos_level, sizeof(qos_level))) {
        printf("Error setting QoS level\n");
        exit(1);
    }

    // Set QoS DSCP
    if (setsockopt(sockfd, SOL_SOCKET, SO_PRIORITY, &qos_dscp, sizeof(qos_dscp))) {
        printf("Error setting QoS DSCP\n");
        exit(1);
    }

    // Connect to server
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = inet_addr("192.168.1.1");
    server_addr.sin_port = htons(1234);

    if (connect(sockfd, (struct sockaddr*)&server_addr, sizeof(server_addr)) < 0) {
        printf("Error connecting to server\n");
        exit(1);
    }

    // Send message to server
    sprintf(buffer, "Hello, World!");
    nbytes = send(sockfd, buffer, strlen(buffer), 0);
    if (nbytes < 0) {
        printf("Error sending message\n");
        exit(1);
    }

    // Receive message from server
    nbytes = recv(sockfd, buffer, BUFFER_SIZE, 0);
    if (nbytes < 0) {
        printf("Error receiving message\n");
        exit(1);
    }
    printf("Received message: %s\n", buffer);

    close(sockfd);
    return 0;
}