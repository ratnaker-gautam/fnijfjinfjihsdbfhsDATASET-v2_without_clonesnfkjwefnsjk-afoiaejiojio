//Falcon-180B DATASET v1.0 Category: Port Scanner ; Style: Ada Lovelace
#include <stdio.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#define PORT_NUMBER "8080"
#define IP_ADDRESS "127.0.0.1"

void scan_port(int sockfd, char* ip_address, int port_number);

int main(int argc, char* argv[]) {
    int sockfd;
    struct sockaddr_in server_addr;
    char* ip_address = IP_ADDRESS;
    int port_number = atoi(PORT_NUMBER);

    sockfd = socket(AF_INET, SOCK_STREAM, 0);

    if (sockfd == -1) {
        printf("Error creating socket\n");
        exit(1);
    }

    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(port_number);
    inet_pton(AF_INET, ip_address, &server_addr.sin_addr);

    if (connect(sockfd, (struct sockaddr*)&server_addr, sizeof(server_addr)) == -1) {
        printf("Error connecting to server\n");
        exit(1);
    }

    printf("Connected to server\n");

    scan_port(sockfd, ip_address, port_number);

    close(sockfd);

    return 0;
}

void scan_port(int sockfd, char* ip_address, int port_number) {
    int i;
    for (i = 1; i <= 65535; i++) {
        if (i == port_number) {
            continue;
        }

        struct sockaddr_in client_addr;
        memset(&client_addr, 0, sizeof(client_addr));
        client_addr.sin_family = AF_INET;
        client_addr.sin_port = htons(i);
        inet_pton(AF_INET, ip_address, &client_addr.sin_addr);

        if (connect(sockfd, (struct sockaddr*)&client_addr, sizeof(client_addr)) == 0) {
            printf("Open port: %d\n", i);
        }
    }
}