//Falcon-180B DATASET v1.0 Category: Chat server ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define TRUE 1
#define FALSE 0
#define MAX 100

// Function to print error and exit
void error(char *msg) {
    perror(msg);
    exit(1);
}

// Function to handle multiple clients
void *handler(void *arg) {
    int client_socket = *(int *)arg;
    char buffer[MAX];

    while(1) {
        bzero(buffer, sizeof(buffer));
        int bytes_received = recv(client_socket, buffer, MAX, 0);

        if(bytes_received <= 0) {
            close(client_socket);
            pthread_exit(NULL);
        }

        send(client_socket, buffer, strlen(buffer), 0);
    }
}

// Main function
int main(int argc, char *argv[]) {
    int server_socket, client_socket;
    int opt = TRUE;
    struct sockaddr_in server_addr, client_addr;

    // Create socket
    if((server_socket = socket(AF_INET, SOCK_STREAM, 0)) == 0) {
        error("socket failed");
    }

    // Set options on the socket
    if(setsockopt(server_socket, SOL_SOCKET, SO_REUSEADDR, (char *)&opt, sizeof(opt))) {
        error("setsockopt");
    }

    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(8888);

    // Bind the socket
    if(bind(server_socket, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        error("bind failed");
    }

    // Listen for incoming connections
    if(listen(server_socket, 3) < 0) {
        error("listen");
    }

    while(1) {
        // Accept a new connection
        if((client_socket = accept(server_socket, (struct sockaddr *)&client_addr, NULL)) < 0) {
            error("accept");
        }

        printf("New client connected\n");

        // Create a new thread to handle the client
        pthread_t thread_id;
        pthread_create(&thread_id, NULL, handler, (void *)&client_socket);
    }

    return 0;
}