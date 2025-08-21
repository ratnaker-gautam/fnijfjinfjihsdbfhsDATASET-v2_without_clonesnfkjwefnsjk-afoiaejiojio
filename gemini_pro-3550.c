//GEMINI-pro DATASET v1.0 Category: TCP/IP Programming ; Style: scalable
#include <stdio.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <pthread.h>
#include <unistd.h>
#include <stdlib.h>

// port number to listen on
#define PORT 8080

// buffer size for receiving data from clients
#define BUFFER_SIZE 4096

// thread function to handle client connections
void* handle_client(void* arg) {
    // extract client socket from argument
    int client_socket = (int) arg;

    // buffer for receiving data from client
    char buffer[BUFFER_SIZE];

    // receive data from client
    int bytes_received = recv(client_socket, buffer, BUFFER_SIZE, 0);

    // check if client closed connection
    if (bytes_received == 0) {
        printf("Client disconnected\n");
        close(client_socket);
        return NULL;
    }

    // process client data
    // ...

    // send data back to client
    send(client_socket, buffer, bytes_received, 0);

    // close client socket
    close(client_socket);

    return NULL;
}

int main() {
    // create a TCP socket
    int server_socket = socket(AF_INET, SOCK_STREAM, 0);

    // set socket to reuse address
    int reuse_addr = 1;
    setsockopt(server_socket, SOL_SOCKET, SO_REUSEADDR, &reuse_addr, sizeof(int));

    // bind socket to port
    struct sockaddr_in server_addr;
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(PORT);
    bind(server_socket, (struct sockaddr*) &server_addr, sizeof(server_addr));

    // listen for incoming connections
    listen(server_socket, 5);

    // accept incoming connections in a loop
    while (1) {
        // accept connection from client
        struct sockaddr_in client_addr;
        socklen_t client_addr_len = sizeof(client_addr);
        int client_socket = accept(server_socket, (struct sockaddr*) &client_addr, &client_addr_len);

        // create a new thread to handle the client connection
        pthread_t thread;
        pthread_create(&thread, NULL, handle_client, (void*) client_socket);
        pthread_detach(thread);
    }

    // close server socket
    close(server_socket);

    return 0;
}