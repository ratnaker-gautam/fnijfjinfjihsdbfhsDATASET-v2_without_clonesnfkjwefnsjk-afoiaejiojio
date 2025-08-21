//Falcon-180B DATASET v1.0 Category: Simple Web Server ; Style: synchronous
#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include<unistd.h>
#include<sys/socket.h>
#include<arpa/inet.h>
#include<fcntl.h>

#define PORT 8080
#define MAX_CLIENTS 5
#define BUFFER_SIZE 1024

int main(){
    int server_socket = socket(AF_INET, SOCK_STREAM, 0);
    struct sockaddr_in server_addr;
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(PORT);
    server_addr.sin_addr.s_addr = INADDR_ANY;

    bind(server_socket, (struct sockaddr*)&server_addr, sizeof(server_addr));
    listen(server_socket, MAX_CLIENTS);

    int client_sockets[MAX_CLIENTS];
    int num_clients = 0;

    while(1){
        int client_socket = accept(server_socket, NULL, NULL);
        if(client_socket < 0){
            printf("Error accepting connection\n");
            continue;
        }

        if(num_clients >= MAX_CLIENTS){
            close(client_socket);
            printf("Server is full\n");
            continue;
        }

        client_sockets[num_clients] = client_socket;
        num_clients++;

        char buffer[BUFFER_SIZE];
        bzero(buffer, BUFFER_SIZE);
        send(client_socket, "HTTP/1.1 200 OK\r\nContent-Type: text/html\r\nConnection: close\r\n\r\n", strlen("HTTP/1.1 200 OK\r\nContent-Type: text/html\r\nConnection: close\r\n\r\n"), 0);

        close(client_socket);
    }

    return 0;
}