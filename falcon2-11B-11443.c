//Falcon2-11B DATASET v1.0 Category: Client Server Application ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

void* client(void* arg) {
    int socket_fd;
    struct sockaddr_in server_addr;
    int msg_len;

    socket_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (socket_fd < 0) {
        perror("Error creating socket");
        exit(1);
    }

    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(8080);
    server_addr.sin_addr.s_addr = inet_addr("127.0.0.1");

    if (connect(socket_fd, (struct sockaddr*)&server_addr, sizeof(server_addr)) < 0) {
        perror("Error connecting to server");
        exit(1);
    }

    printf("Client: Hello, Server!\n");
    if (send(socket_fd, "Hello, Server!", 14, 0) < 0) {
        perror("Error sending message");
        exit(1);
    }

    msg_len = recv(socket_fd, "World, Client!", 13, 0);
    if (msg_len < 0) {
        perror("Error receiving message");
        exit(1);
    }

    printf("Client: Received: %s\n", "World, Client!");

    close(socket_fd);
    return NULL;
}

void* server(void* arg) {
    int socket_fd, newsocket_fd;
    struct sockaddr_in server_addr;
    struct sockaddr_in client_addr;
    socklen_t client_addr_len;
    int msg_len;

    socket_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (socket_fd < 0) {
        perror("Error creating socket");
        exit(1);
    }

    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(8080);
    server_addr.sin_addr.s_addr = htonl(INADDR_ANY);

    if (bind(socket_fd, (struct sockaddr*)&server_addr, sizeof(server_addr)) < 0) {
        perror("Error binding to socket");
        exit(1);
    }

    listen(socket_fd, 5);

    while (1) {
        client_addr_len = sizeof(client_addr);
        newsocket_fd = accept(socket_fd, (struct sockaddr*)&client_addr, &client_addr_len);
        if (newsocket_fd < 0) {
            perror("Error accepting connection");
            exit(1);
        }

        if (connect(newsocket_fd, (struct sockaddr*)&client_addr, sizeof(client_addr)) < 0) {
            perror("Error connecting to client");
            exit(1);
        }

        printf("Server: Hello, Client!\n");
        if (send(newsocket_fd, "Hello, Client!", 13, 0) < 0) {
            perror("Error sending message");
            exit(1);
        }

        msg_len = recv(newsocket_fd, "World, Client!", 13, 0);
        if (msg_len < 0) {
            perror("Error receiving message");
            exit(1);
        }

        printf("Server: Received: %s\n", "World, Client!");

        close(newsocket_fd);
    }

    close(socket_fd);
    return NULL;
}

int main() {
    pthread_t thread1, thread2;
    int status;

    thread1 = pthread_create(&thread1, NULL, client, NULL);
    thread2 = pthread_create(&thread2, NULL, server, NULL);

    pthread_join(thread1, &status);
    pthread_join(thread2, &status);

    return 0;
}