//Falcon-180B DATASET v1.0 Category: Building a POP3 Client ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>

#define PORT 110
#define MAX_COMMAND_LENGTH 1024
#define MAX_RESPONSE_LENGTH 1024

int main() {
    int sockfd;
    struct sockaddr_in server_addr;
    char username[MAX_COMMAND_LENGTH];
    char password[MAX_COMMAND_LENGTH];
    char command[MAX_COMMAND_LENGTH];
    char response[MAX_RESPONSE_LENGTH];

    printf("Enter username: ");
    scanf("%s", username);

    printf("Enter password: ");
    scanf("%s", password);

    sockfd = socket(AF_INET, SOCK_STREAM, 0);

    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(PORT);
    inet_pton(AF_INET, "127.0.0.1", &server_addr.sin_addr);

    connect(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr));

    strcpy(command, "USER ");
    strcat(command, username);
    strcat(command, "\r\n");

    send(sockfd, command, strlen(command), 0);

    receive_response(sockfd, response);

    strcpy(command, "PASS ");
    strcat(command, password);
    strcat(command, "\r\n");

    send(sockfd, command, strlen(command), 0);

    receive_response(sockfd, response);

    strcpy(command, "LIST\r\n");

    send(sockfd, command, strlen(command), 0);

    receive_response(sockfd, response);

    printf("Response: %s\n", response);

    close(sockfd);

    return 0;
}

void receive_response(int sockfd, char* response) {
    int received_bytes = 0;
    char buffer[MAX_RESPONSE_LENGTH];

    while (received_bytes < MAX_RESPONSE_LENGTH) {
        int bytes_received = recv(sockfd, buffer + received_bytes, MAX_RESPONSE_LENGTH - received_bytes, 0);

        if (bytes_received == 0) {
            printf("Connection closed by server.\n");
            exit(1);
        }

        received_bytes += bytes_received;
    }

    response[received_bytes] = '\0';
}