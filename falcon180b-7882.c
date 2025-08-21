//Falcon-180B DATASET v1.0 Category: Network Quality of Service (QoS) monitor ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <netdb.h>
#include <unistd.h>
#include <errno.h>

#define MAX_DATA_SIZE 1024
#define SERVER_PORT 8080
#define SERVER_IP "127.0.0.1"

int main() {
    int sockfd;
    struct sockaddr_in server_addr;
    char send_data[MAX_DATA_SIZE];
    char recv_data[MAX_DATA_SIZE];

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd == -1) {
        printf("Error creating socket\n");
        exit(1);
    }

    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(SERVER_PORT);
    inet_pton(AF_INET, SERVER_IP, &server_addr.sin_addr);

    if (connect(sockfd, (struct sockaddr*)&server_addr, sizeof(server_addr)) == -1) {
        printf("Error connecting to server\n");
        exit(1);
    }

    printf("Connected to server\n");

    while (1) {
        memset(send_data, 0, sizeof(send_data));
        printf("Enter data to send: ");
        fgets(send_data, sizeof(send_data), stdin);

        if (send(sockfd, send_data, strlen(send_data), 0) == -1) {
            printf("Error sending data\n");
            exit(1);
        }

        memset(recv_data, 0, sizeof(recv_data));
        if (recv(sockfd, recv_data, sizeof(recv_data), 0) == -1) {
            printf("Error receiving data\n");
            exit(1);
        }

        printf("Received data: %s\n", recv_data);
    }

    close(sockfd);
    return 0;
}