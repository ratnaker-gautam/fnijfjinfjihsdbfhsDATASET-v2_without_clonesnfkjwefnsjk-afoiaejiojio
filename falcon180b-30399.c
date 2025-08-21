//Falcon-180B DATASET v1.0 Category: Network Ping Test ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <errno.h>

#define BUFFER_SIZE 1024
#define MAX_RETRIES 5
#define RETRY_INTERVAL 1000 // milliseconds

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Usage:./ping <IP address>\n");
        return 1;
    }

    char *ip_address = argv[1];
    struct sockaddr_in server_addr;
    int sockfd = socket(AF_INET, SOCK_STREAM, 0);

    if (sockfd == -1) {
        printf("Error creating socket\n");
        return 1;
    }

    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(7); // Echo port
    inet_pton(AF_INET, ip_address, &server_addr.sin_addr);

    if (connect(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1) {
        printf("Error connecting to server\n");
        close(sockfd);
        return 1;
    }

    char buffer[BUFFER_SIZE];
    int retries = 0;
    while (1) {
        retries++;
        if (retries > MAX_RETRIES) {
            printf("Server not responding\n");
            close(sockfd);
            return 1;
        }

        memset(buffer, 0, BUFFER_SIZE);
        snprintf(buffer, BUFFER_SIZE, "PING\n");

        if (send(sockfd, buffer, strlen(buffer), 0) == -1) {
            printf("Error sending data\n");
            close(sockfd);
            return 1;
        }

        usleep(RETRY_INTERVAL);
    }

    close(sockfd);
    return 0;
}