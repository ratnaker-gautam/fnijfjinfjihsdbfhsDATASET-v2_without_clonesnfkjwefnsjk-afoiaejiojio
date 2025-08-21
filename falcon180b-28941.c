//Falcon-180B DATASET v1.0 Category: Client Server Application ; Style: genious
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>
 
#define PORT 8080
#define MAX 100
 
int main(int argc, char *argv[])
{
    int listen_socket, client_socket;
    struct sockaddr_in server_addr, client_addr;
    char buffer[MAX];
 
    listen_socket = socket(AF_INET, SOCK_STREAM, 0);
 
    if (listen_socket == -1) {
        printf("Error creating socket\n");
        exit(0);
    }
 
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = htonl(INADDR_ANY);
    server_addr.sin_port = htons(PORT);
 
    if (bind(listen_socket, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        printf("Error binding socket\n");
        exit(0);
    }
 
    if (listen(listen_socket, 5) < 0) {
        printf("Error listening\n");
        exit(0);
    }
 
    while (1) {
        printf("Waiting for client to connect...\n");
        int client_size = sizeof(client_addr);
        client_socket = accept(listen_socket, (struct sockaddr *)&client_addr, (socklen_t*)&client_size);
 
        if (client_socket < 0) {
            printf("Error accepting connection\n");
            exit(0);
        }
 
        printf("Client connected\n");
 
        while (1) {
            bzero(buffer, MAX);
            int bytes_received = recv(client_socket, buffer, MAX, 0);
 
            if (bytes_received <= 0) {
                printf("Client disconnected\n");
                close(client_socket);
                break;
            }
 
            printf("Received message: %s\n", buffer);
 
            if (send(client_socket, buffer, strlen(buffer), 0) < 0) {
                printf("Error sending message\n");
                exit(0);
            }
        }
    }
 
    close(listen_socket);
    return 0;
}