//Falcon-180B DATASET v1.0 Category: Drone Remote Control ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <errno.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <pthread.h>

#define PORT 8080
#define BACKLOG 10
#define MAX_CLIENTS 10
#define BUFFER_SIZE 1024

int sockfd, newsockfd, master_socket;
struct sockaddr_in server_addr, client_addr;
int opt = 1;
int addrlen = sizeof(client_addr);
char buffer[BUFFER_SIZE];

void *handle_client(void *arg) {
    int client_socket = *(int *) arg;
    char *response = "HTTP/1.1 200 OK\r\nContent-Type: text/html\r\n\r\n<!DOCTYPE html><html><body><h1>Welcome to my Drone Remote Control Server!</h1></body></html>";
    int bytes_sent = send(client_socket, response, strlen(response), 0);
    if (bytes_sent == -1) {
        perror("send");
    }
    close(client_socket);
}

int main() {
    int i, max_clients, client_socket, valread, sd;
    char send_buffer[1024];
    pthread_t thread_id;

    // Create socket
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd == 0) {
        perror("socket failed");
        exit(1);
    }

    // Set options on the socket
    setsockopt(sockfd, SOL_SOCKET, SO_REUSEADDR | SO_REUSEPORT, &opt, sizeof(opt));

    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(PORT);

    // Bind
    if (bind(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("bind failed");
        exit(1);
    }

    // Listen
    if (listen(sockfd, BACKLOG) < 0) {
        perror("listen");
        exit(1);
    }

    printf("The server is running...\n");

    while (1) {
        addrlen = sizeof(client_addr);
        client_socket = accept(sockfd, (struct sockaddr *)&client_addr, (socklen_t*)&addrlen);
        if (client_socket < 0) {
            perror("accept");
        } else {
            printf("New connection, socket fd is %d\n", client_socket);
            pthread_create(&thread_id, NULL, handle_client, (void *)&client_socket);
        }
    }

    return 0;
}