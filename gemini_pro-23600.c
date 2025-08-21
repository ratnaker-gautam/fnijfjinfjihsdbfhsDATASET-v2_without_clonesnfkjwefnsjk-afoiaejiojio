//GEMINI-pro DATASET v1.0 Category: Encryption ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 4444
#define BUF_SIZE 256

typedef struct {
    char buffer[BUF_SIZE];
    size_t size;
} message_t;

typedef struct {
    int sockfd;
    struct sockaddr_in server_addr;
} connection_t;

void create_connection(connection_t *connection) {
    connection->sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (connection->sockfd == -1) {
        perror("socket");
        exit(EXIT_FAILURE);
    }

    connection->server_addr.sin_family = AF_INET;
    connection->server_addr.sin_port = htons(PORT);
    connection->server_addr.sin_addr.s_addr = inet_addr("127.0.0.1");

    if (connect(connection->sockfd, (struct sockaddr *) &connection->server_addr, sizeof(connection->server_addr)) == -1) {
        perror("connect");
        exit(EXIT_FAILURE);
    }
}

void send_message(connection_t *connection, message_t *message) {
    if (send(connection->sockfd, message->buffer, message->size, 0) == -1) {
        perror("send");
        exit(EXIT_FAILURE);
    }
}

void receive_message(connection_t *connection, message_t *message) {
    if (recv(connection->sockfd, message->buffer, BUF_SIZE, 0) == -1) {
        perror("recv");
        exit(EXIT_FAILURE);
    }

    message->size = strlen(message->buffer);
}

void close_connection(connection_t *connection) {
    close(connection->sockfd);
}

int main() {
    connection_t connection;
    message_t message;

    create_connection(&connection);

    message.size = strlen("Hello world!");
    strcpy(message.buffer, "Hello world!");
    send_message(&connection, &message);

    receive_message(&connection, &message);
    printf("%s\n", message.buffer);

    close_connection(&connection);

    return 0;
}