//Falcon-180B DATASET v1.0 Category: Networking ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <pthread.h>

#define BUFFER_SIZE 1024

//Function to handle client requests
void *handle_client(void *socket_desc) {
    int client_socket = *((int *) socket_desc);
    char buffer[BUFFER_SIZE];
    while(1) {
        memset(buffer, 0, BUFFER_SIZE);
        int bytes_received = recv(client_socket, buffer, BUFFER_SIZE, 0);
        if(bytes_received <= 0)
            break;
        printf("Received message: %s\n", buffer);
    }
    close(client_socket);
    pthread_exit(0);
}

int main() {
    int server_socket, client_socket;
    struct sockaddr_in server_addr, client_addr;
    int opt = 1;
    int addrlen = sizeof(client_addr);

    //Create socket
    server_socket = socket(AF_INET, SOCK_STREAM, 0);
    if(server_socket == -1) {
        printf("Socket creation failed\n");
        exit(EXIT_FAILURE);
    }

    //Set socket options
    if(setsockopt(server_socket, SOL_SOCKET, SO_REUSEADDR | SO_REUSEPORT, &opt, sizeof(opt))) {
        printf("setsockopt() failed\n");
        exit(EXIT_FAILURE);
    }

    //Bind socket to localhost and port 8080
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(8080);

    if(bind(server_socket, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        printf("bind() failed\n");
        exit(EXIT_FAILURE);
    }

    //Start listening for client connections
    if(listen(server_socket, 5) < 0) {
        printf("listen() failed\n");
        exit(EXIT_FAILURE);
    }

    while(1) {
        //Accept client connection
        client_socket = accept(server_socket, (struct sockaddr *)&client_addr, (socklen_t*)&addrlen);
        if(client_socket < 0) {
            printf("accept() failed\n");
            exit(EXIT_FAILURE);
        }

        //Create thread to handle client request
        pthread_t thread_id;
        pthread_create(&thread_id, NULL, handle_client, (void *)&client_socket);
    }

    close(server_socket);
    return 0;
}