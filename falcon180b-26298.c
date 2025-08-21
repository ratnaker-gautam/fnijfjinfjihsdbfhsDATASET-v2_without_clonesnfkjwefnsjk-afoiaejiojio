//Falcon-180B DATASET v1.0 Category: Wi-Fi Signal Strength Analyzer ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <errno.h>

#define BUFFER_SIZE 1024

int main(int argc, char *argv[]) {
    int sockfd, n;
    int opt = 1;
    struct sockaddr_in server_addr;
    char send_buffer[BUFFER_SIZE];
    char recv_buffer[BUFFER_SIZE];
    int addrlen = sizeof(server_addr);

    // Create socket
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        printf("Socket creation failed\n");
        exit(1);
    }

    // Set options on the socket
    if (setsockopt(sockfd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt))) {
        printf("setsockopt failed\n");
        exit(1);
    }

    // Connect to Wi-Fi access point
    server_addr.sin_family = AF_INET;
    inet_pton(AF_INET, "192.168.1.1", &server_addr.sin_addr);
    server_addr.sin_port = htons(9090);

    if (connect(sockfd, (struct sockaddr *)&server_addr, addrlen) < 0) {
        printf("Connect failed\n");
        exit(1);
    }

    // Send request for signal strength
    sprintf(send_buffer, "GET /signal_strength HTTP/1.1\r\nHost: 192.168.1.1:9090\r\nConnection: close\r\n\r\n");

    if (send(sockfd, send_buffer, strlen(send_buffer), 0) < 0) {
        printf("Send failed\n");
        exit(1);
    }

    // Receive signal strength response
    n = recv(sockfd, recv_buffer, BUFFER_SIZE, 0);
    if (n < 0) {
        printf("Recv failed\n");
        exit(1);
    }

    printf("Signal strength: %s\n", recv_buffer);

    // Close socket
    close(sockfd);

    return 0;
}