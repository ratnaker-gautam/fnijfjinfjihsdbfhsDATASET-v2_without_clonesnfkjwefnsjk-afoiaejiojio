//Falcon-180B DATASET v1.0 Category: Chat server ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netdb.h>

#define TRUE 1
#define FALSE 0
#define PORT 8080
#define BACKLOG 10

// Function to print error message and exit
void error(char *msg) {
    perror(msg);
    exit(1);
}

// Function to handle each client connection
void handle_client(int client_socket) {
    char buffer[1024];
    while(1) {
        memset(buffer, 0, sizeof(buffer));
        int bytes_received = recv(client_socket, buffer, sizeof(buffer), 0);
        if(bytes_received <= 0) {
            break;
        }
        printf("Client (%d) sent: %s\n", client_socket, buffer);
        send(client_socket, buffer, strlen(buffer), 0);
    }
    close(client_socket);
}

// Main function to start the chat server
int main() {
    int server_socket;
    struct sockaddr_in server_addr;

    // Create socket
    if((server_socket = socket(AF_INET, SOCK_STREAM, 0)) == 0) {
        error("socket failed");
    }

    // Set server address
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = htonl(INADDR_ANY);
    server_addr.sin_port = htons(PORT);

    // Bind socket to address
    if(bind(server_socket, (struct sockaddr*)&server_addr, sizeof(server_addr)) < 0) {
        error("bind failed");
    }

    // Listen for incoming connections
    if(listen(server_socket, BACKLOG) < 0) {
        error("listen failed");
    }

    printf("Chat server is running on port %d\n", PORT);

    while(1) {
        // Accept new client connection
        int client_socket;
        if((client_socket = accept(server_socket, NULL, NULL)) < 0) {
            error("accept failed");
        }
        printf("New client connected (%d)\n", client_socket);

        // Start new thread to handle client
        pthread_t thread_id;
        if(pthread_create(&thread_id, NULL, (void*)handle_client, (void*)&client_socket)!= 0) {
            error("pthread_create failed");
        }
    }

    return 0;
}