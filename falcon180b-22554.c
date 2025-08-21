//Falcon-180B DATASET v1.0 Category: Building a SMTP Client ; Style: Cryptic
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <time.h>

#define SERVER "127.0.0.1"
#define PORT 25
#define BUFFER_SIZE 1024

int main() {
    int sockfd, n;
    struct sockaddr_in server_addr;
    char buffer[BUFFER_SIZE];
    time_t t;

    sockfd = socket(AF_INET, SOCK_STREAM, 0);

    if (sockfd == -1) {
        printf("Error creating socket\n");
        exit(1);
    }

    printf("Socket created\n");

    memset(&server_addr, 0, sizeof(server_addr));

    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = inet_addr(SERVER);
    server_addr.sin_port = htons(PORT);

    if (connect(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1) {
        printf("Error connecting to server\n");
        exit(1);
    }

    printf("Connected to server\n");

    while (1) {
        printf("Enter message: ");
        fgets(buffer, BUFFER_SIZE, stdin);

        if (strlen(buffer) > 0) {
            buffer[strlen(buffer) - 1] = '\0';

            time(&t);
            printf("Current time: %s\n", ctime(&t));

            send(sockfd, buffer, strlen(buffer), 0);

            memset(buffer, 0, BUFFER_SIZE);
        }

        n = recv(sockfd, buffer, BUFFER_SIZE, 0);

        if (n > 0) {
            printf("Received message: %s\n", buffer);
        } else {
            printf("Disconnected from server\n");
            exit(1);
        }
    }

    close(sockfd);

    return 0;
}