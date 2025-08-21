//Falcon-180B DATASET v1.0 Category: Simple Web Server ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <fcntl.h>
#include <errno.h>

#define TRUE 1
#define FALSE 0
#define BUFFERSIZE 1024

//Function to handle client requests
void handle_client(int client_socket) {
    char request[BUFFERSIZE];
    char response[BUFFERSIZE];
    int bytes_received = 0;

    //Receive request from client
    while ((bytes_received = recv(client_socket, request, BUFFERSIZE, 0)) > 0) {
        //Echo the request back to the client
        strcpy(response, request);
        send(client_socket, response, strlen(response), 0);
    }

    //Close the client socket
    close(client_socket);
}

int main() {
    int server_socket, client_socket;
    struct sockaddr_in server_addr, client_addr;

    //Create socket
    if ((server_socket = socket(AF_INET, SOCK_STREAM, 0)) == 0) {
        perror("socket");
        exit(EXIT_FAILURE);
    }

    //Set server address
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(8080);
    server_addr.sin_addr.s_addr = INADDR_ANY;

    //Bind socket to address
    if (bind(server_socket, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("bind");
        exit(EXIT_FAILURE);
    }

    //Listen for incoming connections
    if (listen(server_socket, 5) < 0) {
        perror("listen");
        exit(EXIT_FAILURE);
    }

    while (TRUE) {
        //Accept incoming connection
        if ((client_socket = accept(server_socket, (struct sockaddr *)&client_addr, NULL)) < 0) {
            perror("accept");
            exit(EXIT_FAILURE);
        }

        //Handle client request in a separate thread
        pthread_t thread_id;
        if (pthread_create(&thread_id, NULL, (void *)handle_client, (void *)client_socket)!= 0) {
            perror("pthread_create");
            exit(EXIT_FAILURE);
        }
    }

    return 0;
}