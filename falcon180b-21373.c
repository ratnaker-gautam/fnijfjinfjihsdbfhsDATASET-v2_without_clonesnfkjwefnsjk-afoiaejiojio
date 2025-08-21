//Falcon-180B DATASET v1.0 Category: Network Ping Test ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <errno.h>

#define MAX_DATA_SIZE 1024
#define SERVER_PORT 8080
#define SERVER_IP "127.0.0.1"

int main(int argc, char *argv[]) {
    int sockfd, numbytes;
    struct sockaddr_in server_addr;
    char send_data[MAX_DATA_SIZE];
    char recv_data[MAX_DATA_SIZE];

    printf("Starting ping test...\n");

    if ((sockfd = socket(AF_INET, SOCK_STREAM, 0)) == 0) {
        printf("Error opening socket\n");
        exit(1);
    }

    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(SERVER_PORT);
    server_addr.sin_addr.s_addr = inet_addr(SERVER_IP);

    if (connect(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        printf("Error connecting to server\n");
        exit(1);
    }

    printf("Connected to server\n");

    while (1) {
        memset(send_data, 'A', MAX_DATA_SIZE);
        numbytes = send(sockfd, send_data, MAX_DATA_SIZE, 0);

        if (numbytes < 0) {
            printf("Error sending data\n");
            exit(1);
        }

        printf("Sent %d bytes\n", numbytes);

        memset(recv_data, 0, MAX_DATA_SIZE);
        numbytes = recv(sockfd, recv_data, MAX_DATA_SIZE, 0);

        if (numbytes < 0) {
            printf("Error receiving data\n");
            exit(1);
        }

        printf("Received %d bytes\n", numbytes);

        if (numbytes == 0) {
            printf("Server closed connection\n");
            break;
        }
    }

    close(sockfd);
    printf("Ping test complete\n");

    return 0;
}