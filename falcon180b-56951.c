//Falcon-180B DATASET v1.0 Category: TCP/IP Programming ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <netinet/in.h>
#include <netdb.h>

#define SERVER_PORT 8080
#define BUFFER_SIZE 1024

int main() {
    int sockfd;
    struct sockaddr_in server_addr;
    char send_buffer[BUFFER_SIZE];
    char receive_buffer[BUFFER_SIZE];

    sockfd = socket(AF_INET, SOCK_STREAM, 0);

    if (sockfd == -1) {
        printf("Error creating socket\n");
        exit(1);
    }

    printf("Socket created successfully\n");

    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(SERVER_PORT);
    inet_pton(AF_INET, "127.0.0.1", &server_addr.sin_addr);

    if (connect(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1) {
        printf("Error connecting to server\n");
        exit(1);
    }

    printf("Connected to server\n");

    while (1) {
        memset(send_buffer, '\0', BUFFER_SIZE);
        memset(receive_buffer, '\0', BUFFER_SIZE);

        printf("Enter message to send: ");
        fgets(send_buffer, BUFFER_SIZE, stdin);

        send(sockfd, send_buffer, strlen(send_buffer), 0);

        printf("Message sent\n");

        if (recv(sockfd, receive_buffer, BUFFER_SIZE, 0) == -1) {
            printf("Error receiving message\n");
            exit(1);
        }

        printf("Received message: %s\n", receive_buffer);
    }

    close(sockfd);

    return 0;
}