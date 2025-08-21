//Falcon2-11B DATASET v1.0 Category: Smart home automation ; Style: surprised
#include <stdio.h>
#include <unistd.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <netdb.h>
#include <stdbool.h>
#include <pthread.h>
#include <time.h>

#define PORT 8080
#define BUFFER_SIZE 1024

// Structure to hold socket and client info
struct client_info {
    int socket;
    char name[20];
    char message[BUFFER_SIZE];
    struct sockaddr_in client_address;
};

// Function to create a new socket and bind it to a port
int create_socket() {
    int sockfd;
    if ((sockfd = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
        perror("Error in socket creation");
        exit(1);
    }
    if (setsockopt(sockfd, SOL_SOCKET, SO_REUSEADDR, &(int){1}, sizeof(int)) < 0) {
        perror("Error in setsockopt");
        exit(1);
    }
    struct sockaddr_in server_address;
    server_address.sin_family = AF_INET;
    server_address.sin_port = htons(PORT);
    server_address.sin_addr.s_addr = INADDR_ANY;
    if (bind(sockfd, (struct sockaddr*)&server_address, sizeof(server_address)) < 0) {
        perror("Error in bind");
        exit(1);
    }
    if (listen(sockfd, 3) < 0) {
        perror("Error in listen");
        exit(1);
    }
    return sockfd;
}

// Function to accept a new connection and store client info
void accept_connection(int sockfd) {
    int new_socket;
    struct sockaddr_in client_address;
    socklen_t client_length = sizeof(client_address);
    new_socket = accept(sockfd, (struct sockaddr*)&client_address, &client_length);
    if (new_socket < 0) {
        perror("Error in accept");
        exit(1);
    }
    struct client_info new_client;
    new_client.socket = new_socket;
    strcpy(new_client.name, "Unknown");
    strcpy(new_client.message, "Welcome to the Smart Home!");
    memset(&(new_client.client_address), 0, sizeof(new_client.client_address));
    new_client.client_address.sin_family = AF_INET;
    new_client.client_address.sin_port = htons(new_socket);
    new_client.client_address.sin_addr.s_addr = inet_addr(client_address.sin_addr.s_addr);
    printf("Connection from %s\n", inet_ntoa(new_client.client_address.sin_addr));
    printf("Message: %s\n", new_client.message);
    printf("Name: %s\n", new_client.name);
}

// Function to read and process messages from clients
void process_messages(int sockfd) {
    int new_socket;
    struct sockaddr_in client_address;
    socklen_t client_length = sizeof(client_address);
    new_socket = accept(sockfd, (struct sockaddr*)&client_address, &client_length);
    if (new_socket < 0) {
        perror("Error in accept");
        exit(1);
    }
    char buffer[BUFFER_SIZE];
    struct client_info new_client;
    new_client.socket = new_socket;
    strcpy(new_client.name, "Unknown");
    strcpy(new_client.message, "Welcome to the Smart Home!");
    memset(&(new_client.client_address), 0, sizeof(new_client.client_address));
    new_client.client_address.sin_family = AF_INET;
    new_client.client_address.sin_port = htons(new_socket);
    new_client.client_address.sin_addr.s_addr = inet_addr(client_address.sin_addr.s_addr);
    printf("Connection from %s\n", inet_ntoa(new_client.client_address.sin_addr));
    printf("Message: %s\n", new_client.message);
    printf("Name: %s\n", new_client.name);
    while (true) {
        memset(buffer, 0, BUFFER_SIZE);
        memset(new_client.message, 0, BUFFER_SIZE);
        if (read(new_socket, buffer, BUFFER_SIZE) < 0) {
            perror("Error in read");
            exit(1);
        }
        printf("Received: %s\n", buffer);
        printf("Sending: %s\n", new_client.message);
        if (write(new_socket, new_client.message, strlen(new_client.message)) < 0) {
            perror("Error in write");
            exit(1);
        }
    }
}

// Function to run the server
void run_server() {
    int sockfd;
    if ((sockfd = create_socket()) < 0) {
        perror("Error in create_socket");
        exit(1);
    }
    accept_connection(sockfd);
    process_messages(sockfd);
    close(sockfd);
}

int main() {
    int sockfd;
    if ((sockfd = create_socket()) < 0) {
        perror("Error in create_socket");
        exit(1);
    }
    run_server();
    return 0;
}