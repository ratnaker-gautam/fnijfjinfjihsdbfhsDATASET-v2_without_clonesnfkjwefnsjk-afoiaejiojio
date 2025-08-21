//Falcon2-11B DATASET v1.0 Category: Chat server ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 8080

// Global variables
int server_socket;
int max_clients = 5;
int num_clients = 0;
char client_data[2048];

// Function to handle client requests
void handle_client(int client_socket) {
    int n;
    char buf[2048];
    while (1) {
        n = recv(client_socket, buf, 2048, 0);
        if (n <= 0) {
            printf("Connection closed by client.\n");
            break;
        }
        printf("Client: %s\n", buf);
        if (strstr(buf, "quit\n")!= NULL) {
            printf("Client %d quit.\n", num_clients);
            close(client_socket);
            num_clients--;
        } else {
            send(client_socket, buf, strlen(buf), 0);
        }
    }
}

// Function to accept incoming connections
void accept_connections() {
    int client_socket;
    while (num_clients < max_clients) {
        client_socket = accept(server_socket, NULL, NULL);
        if (client_socket < 0) {
            perror("accept");
            exit(1);
        }
        printf("New client connected: %d\n", num_clients);
        num_clients++;
        pthread_t thread;
        pthread_create(&thread, NULL, handle_client, (void *)client_socket);
    }
}

// Function to start the server
int start_server() {
    struct sockaddr_in serv_addr;
    int opt = 1;
    int yes = 1;
    if ((server_socket = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
        perror("socket");
        exit(1);
    }
    bzero((char *) &serv_addr, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = INADDR_ANY;
    serv_addr.sin_port = htons(PORT);
    if (bind(server_socket, (struct sockaddr *) &serv_addr, sizeof(serv_addr)) < 0) {
        perror("bind");
        exit(1);
    }
    if (listen(server_socket, 5) < 0) {
        perror("listen");
        exit(1);
    }
    if (setsockopt(server_socket, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt)) < 0) {
        perror("setsockopt");
        exit(1);
    }
    if (setsockopt(server_socket, SOL_SOCKET, SO_REUSEPORT, &yes, sizeof(yes)) < 0) {
        perror("setsockopt");
        exit(1);
    }
    accept_connections();
    return 0;
}

int main(int argc, char *argv[]) {
    if (start_server() < 0) {
        fprintf(stderr, "Error starting server\n");
        return 1;
    }
    return 0;
}