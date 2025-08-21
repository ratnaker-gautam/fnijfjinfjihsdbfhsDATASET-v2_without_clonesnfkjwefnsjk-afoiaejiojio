//Falcon-180B DATASET v1.0 Category: Network Ping Test ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <netdb.h>

#define BUFFER_SIZE 1024

// Function to print the usage instructions
void print_usage() {
    printf("Usage:./program <IP address or hostname>\n");
}

// Function to send a ping request and receive a response
int ping(char* hostname) {
    int sockfd = socket(AF_INET, SOCK_DGRAM, 0);
    struct sockaddr_in server_addr;
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(7);
    inet_pton(AF_INET, hostname, &server_addr.sin_addr);

    char buffer[BUFFER_SIZE];
    memset(buffer, 0, BUFFER_SIZE);
    strcpy(buffer, "PING");
    sendto(sockfd, buffer, strlen(buffer), 0, (struct sockaddr*)&server_addr, sizeof(server_addr));

    int bytes_received = recvfrom(sockfd, buffer, BUFFER_SIZE, 0, NULL, NULL);
    close(sockfd);

    if (bytes_received > 0) {
        if (strncmp(buffer, "PING", strlen("PING")) == 0) {
            return 1;
        }
    }

    return 0;
}

// Main function
int main(int argc, char* argv[]) {
    if (argc!= 2) {
        print_usage();
        return 1;
    }

    char* hostname = argv[1];
    int result = ping(hostname);

    if (result == 1) {
        printf("Host is alive\n");
    } else {
        printf("Host is not alive\n");
    }

    return 0;
}