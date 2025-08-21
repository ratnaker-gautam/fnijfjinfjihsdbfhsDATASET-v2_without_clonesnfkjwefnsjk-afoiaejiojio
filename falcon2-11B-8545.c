//Falcon2-11B DATASET v1.0 Category: Remote control Vehicle Simulation ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <string.h>

// Define constants
#define PORT 8080
#define BUFFER_SIZE 1024
#define MAX_CONNECTIONS 10

// Function prototypes
void* client_thread(void* arg);
void server_loop();
void handle_client(int client_socket);
void send_message(int client_socket, char* message);
void* send_message_thread(void* arg);
void* client_thread(void* arg) {
    int client_socket = (int)arg;
    char buffer[BUFFER_SIZE];
    while(1) {
        memset(buffer, 0, BUFFER_SIZE);
        recv(client_socket, buffer, BUFFER_SIZE, 0);
        printf("Received message: %s\n", buffer);
        send_message(client_socket, "Message received");
    }
    return NULL;
}
void server_loop() {
    int server_socket, client_socket, portno, newsockfd, valread, addrlen;
    struct sockaddr_in serv_addr, cli_addr;
    char buffer[BUFFER_SIZE];
    int num_connections = 0;
    pid_t thread_id;
    while(1) {
        server_socket = socket(AF_INET, SOCK_STREAM, 0);
        if(server_socket < 0) {
            perror("Socket creation failed");
            exit(EXIT_FAILURE);
        }
        bzero((char *)&serv_addr, sizeof(serv_addr));
        serv_addr.sin_family = AF_INET;
        serv_addr.sin_addr.s_addr = INADDR_ANY;
        serv_addr.sin_port = htons(PORT);
        if(bind(server_socket, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
            perror("Binding failed");
            exit(EXIT_FAILURE);
        }
        if(listen(server_socket, MAX_CONNECTIONS) < 0) {
            perror("Listen failed");
            exit(EXIT_FAILURE);
        }
        while(num_connections < MAX_CONNECTIONS) {
            newsockfd = accept(server_socket, (struct sockaddr *)&cli_addr, (socklen_t*)&addrlen);
            if(newsockfd < 0) {
                perror("Accept failed");
                exit(EXIT_FAILURE);
            }
            num_connections++;
            thread_id = fork();
            if(thread_id == 0) {
                close(server_socket);
                handle_client(newsockfd);
                exit(EXIT_SUCCESS);
            }
        }
        close(server_socket);
    }
    return NULL;
}
void handle_client(int client_socket) {
    char buffer[BUFFER_SIZE];
    memset(buffer, 0, BUFFER_SIZE);
    send_message(client_socket, "Welcome to the remote control vehicle simulation!");
    while(1) {
        memset(buffer, 0, BUFFER_SIZE);
        recv(client_socket, buffer, BUFFER_SIZE, 0);
        printf("Received message: %s\n", buffer);
        send_message(client_socket, "Message received");
    }
}
void send_message(int client_socket, char* message) {
    write(client_socket, message, strlen(message));
}
void* send_message_thread(void* arg) {
    int client_socket = (int)arg;
    char buffer[BUFFER_SIZE];
    while(1) {
        memset(buffer, 0, BUFFER_SIZE);
        send_message(client_socket, "Message sent");
        usleep(100000); // sleep for 100 ms
        send_message(client_socket, "Message sent");
        usleep(100000); // sleep for 100 ms
    }
    return NULL;
}
int main() {
    server_loop();
    return 0;
}