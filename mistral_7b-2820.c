//MISTRAL-7B DATASET v1.0 Category: Port Scanner ; Style: recursive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/types.h>
#include <sys/socket.h>

#define BUFFER_SIZE 1024
#define PORT_START 1
#define PORT_END 65535

void scan(int start_port, int end_port, char *ip_address) {
    int sockfd, ret;
    struct sockaddr_in server_address;
    char buffer[BUFFER_SIZE];

    if (end_port <= start_port) {
        printf("End port is less than or equal to start port.\n");
        return;
    }

    sockfd = socket(AF_INET, SOCK_STREAM, 0);

    memset(&server_address, 0, sizeof(server_address));
    server_address.sin_family = AF_INET;
    inet_pton(AF_INET, ip_address, &server_address.sin_addr);
    server_address.sin_port = htons(start_port);

    ret = connect(sockfd, (struct sockaddr *) &server_address, sizeof(server_address));

    if (ret < 0) {
        perror("Error connecting to socket");
        close(sockfd);
        scan(end_port, start_port, ip_address); // recursive call with swapped ports
        return;
    }

    printf("Port %d open\n", start_port);

    send(sockfd, "Hello, World!\n", strlen("Hello, World!\n"), 0);

    recv(sockfd, buffer, BUFFER_SIZE, 0);

    printf("Received: %s\n", buffer);

    close(sockfd);

    scan(start_port + 1, end_port, ip_address);
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        printf("Usage: %s <ip_address>\n", argv[0]);
        return -1;
    }

    scan(PORT_START, PORT_END, argv[1]);

    return 0;
}