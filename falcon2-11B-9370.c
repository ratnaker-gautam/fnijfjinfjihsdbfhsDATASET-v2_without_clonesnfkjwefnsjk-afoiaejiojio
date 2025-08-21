//Falcon2-11B DATASET v1.0 Category: Intrusion detection system ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/ip.h>
#include <netinet/tcp.h>
#include <netinet/udp.h>
#include <netdb.h>
#include <pthread.h>

// Function to handle incoming connections
void *handle_connection(void *arg) {
    int client_socket, n;
    struct sockaddr_in client_addr;
    char buffer[1024];

    // Accept incoming connection
    client_socket = *(int*)arg;
    n = sizeof(client_addr);
    bzero(buffer, sizeof(buffer));
    if ((recv(client_socket, &client_addr, n, 0)) < 0) {
        perror("Error receiving client address");
        return NULL;
    }

    printf("New connection from %s:%d\n", inet_ntoa(client_addr.sin_addr), ntohs(client_addr.sin_port));

    // Read data from client
    while ((n = read(client_socket, buffer, sizeof(buffer))) > 0) {
        printf("Received data from client: %s\n", buffer);
    }

    printf("Disconnecting from client\n");
    close(client_socket);
    return NULL;
}

// Function to create a socket and bind it to a port
int create_socket(int port) {
    int sockfd, yes = 1;
    struct sockaddr_in serv_addr;

    // Create socket
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("Error creating socket");
        exit(1);
    }

    // Set socket options
    if (setsockopt(sockfd, SOL_SOCKET, SO_REUSEADDR, &yes, sizeof(int)) < 0) {
        perror("Error setting socket options");
        exit(1);
    }

    // Set socket address
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_port = htons(port);
    serv_addr.sin_addr.s_addr = INADDR_ANY;
    if (bind(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
        perror("Error binding socket");
        exit(1);
    }

    // Start listening for connections
    if (listen(sockfd, 5) < 0) {
        perror("Error listening for connections");
        exit(1);
    }

    return sockfd;
}

// Main function
int main() {
    int sockfd, client_socket, port = 8080;
    struct sockaddr_in serv_addr;
    pthread_t thread;

    // Create socket and start listening for connections
    sockfd = create_socket(port);
    printf("Listening for connections on port %d\n", port);

    // Create thread to handle incoming connections
    pthread_create(&thread, NULL, handle_connection, (void *)&sockfd);

    // Keep listening for connections until program is terminated
    while (1) {
        sleep(60);
    }

    return 0;
}