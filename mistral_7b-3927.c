//MISTRAL-7B DATASET v1.0 Category: TCP/IP Programming ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <netinet/in.h>

#define PORT 8080
#define BUFFER_SIZE 1024
#define SEND_BUF_SIZE 512

void error_exit(const char *msg) {
    perror(msg);
    exit(EXIT_FAILURE);
}

int main(int argc, char const *argv[]) {
    int sockfd, new_sockfd, read_size;
    struct sockaddr_in server_addr, client_addr;
    char buffer[BUFFER_SIZE], send_buffer[SEND_BUF_SIZE];

    if (argc != 2) {
        fprintf(stderr, "Usage: %s <IP_ADDRESS>\n", argv[0]);
        exit(EXIT_FAILURE);
    }

    if ((sockfd = socket(AF_INET, SOCK_STREAM, 0)) == -1)
        error_exit("socket creation failed");

    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = inet_addr(argv[1]);
    server_addr.sin_port = htons(PORT);

    if (connect(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0)
        error_exit("connection failed");

    while (1) {
        read_size = recv(sockfd, buffer, BUFFER_SIZE, 0);
        if (read_size <= 0) {
            printf("Client disconnected\n");
            break;
        }

        printf("Received: %s\n", buffer);

        strcpy(send_buffer, "You said: ");
        strcat(send_buffer, buffer);

        send(sockfd, send_buffer, strlen(send_buffer), 0);
    }

    close(sockfd);

    if ((new_sockfd = socket(AF_INET, SOCK_STREAM, 0)) == -1)
        error_exit("socket creation failed");

    memset(&client_addr, 0, sizeof(client_addr));
    client_addr.sin_family = AF_INET;
    client_addr.sin_port = htons(PORT);
    client_addr.sin_addr.s_addr = htonl(INADDR_ANY);

    if (bind(new_sockfd, (struct sockaddr *)&client_addr, sizeof(client_addr)) < 0)
        error_exit("binding failed");

    listen(new_sockfd, 5);

    printf("Listening on port %d...\n", PORT);

    while (1) {
        int client_sockfd = accept(new_sockfd, NULL, NULL);
        if (client_sockfd < 0)
            error_exit("accept failed");

        printf("Accepted connection from client\n");

        while (1) {
            read_size = recv(client_sockfd, buffer, BUFFER_SIZE, 0);
            if (read_size <= 0) {
                printf("Client disconnected\n");
                close(client_sockfd);
                break;
            }

            printf("Received: %s\n", buffer);

            strcpy(send_buffer, "Echo: ");
            strcat(send_buffer, buffer);

            send(client_sockfd, send_buffer, strlen(send_buffer), 0);
        }

        close(client_sockfd);
    }

    close(new_sockfd);

    return 0;
}