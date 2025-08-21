//Falcon2-11B DATASET v1.0 Category: Chat server ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <pthread.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <netdb.h>

// Function to receive and display message from client
void* receiveMessage(void *clientSocket) {
    int socket = *(int *)clientSocket;
    char buffer[1024];
    while(1) {
        bzero(buffer, 1024);
        int n = read(socket, buffer, 1024);
        if (n <= 0)
            break;
        printf("Server: %s\n", buffer);
        bzero(buffer, 1024);
    }
    return NULL;
}

// Function to send message to client
void* sendMessage(void *clientSocket) {
    int socket = *(int *)clientSocket;
    char message[1024];
    while(1) {
        printf("Enter message: ");
        fgets(message, 1024, stdin);
        bzero(message, 1024);
        if (strcmp(message, "quit") == 0)
            break;
        int n = write(socket, message, strlen(message));
        if (n < 0)
            break;
    }
    return NULL;
}

int main() {
    int server_fd, client_fd, n;
    struct sockaddr_in server_addr, client_addr;
    char buffer[1024];
    pthread_t thread_receive, thread_send;

    server_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (server_fd < 0) {
        printf("ERROR opening socket\n");
        exit(1);
    }

    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(8000);
    n = bind(server_fd, (struct sockaddr*)&server_addr, sizeof(server_addr));
    if (n < 0) {
        printf("ERROR on binding\n");
        exit(1);
    }

    n = listen(server_fd, 5);
    if (n < 0) {
        printf("ERROR on listen\n");
        exit(1);
    }

    while(1) {
        client_fd = accept(server_fd, (struct sockaddr*)&client_addr, (socklen_t*)&n);
        if (client_fd < 0) {
            printf("ERROR on accept\n");
            exit(1);
        }

        pthread_create(&thread_receive, NULL, receiveMessage, (void *)&client_fd);
        pthread_create(&thread_send, NULL, sendMessage, (void *)&client_fd);
    }

    return 0;
}