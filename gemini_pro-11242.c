//GEMINI-pro DATASET v1.0 Category: Networking ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <netinet/in.h>

/* Define the maximum number of clients that can be connected to the server */
#define MAX_CLIENTS 10

/* Define the maximum size of the message that can be sent or received */
#define MAX_MESSAGE_SIZE 1024

/* Define the port number that the server will listen on */
#define PORT 8080

/* Create a socket for the server to listen on */
int create_server_socket() {
    int server_socket;

    /* Create a new socket */
    server_socket = socket(AF_INET, SOCK_STREAM, 0);

    /* Check if the socket was created successfully */
    if (server_socket == -1) {
        perror("socket");
        exit(1);
    }

    /* Return the server socket */
    return server_socket;
}

/* Bind the server socket to the specified port */
void bind_server_socket(int server_socket, int port) {
    struct sockaddr_in server_address;

    /* Set the server address */
    memset(&server_address, 0, sizeof(server_address));
    server_address.sin_family = AF_INET;
    server_address.sin_port = htons(port);
    server_address.sin_addr.s_addr = INADDR_ANY;

    /* Bind the server socket to the server address */
    if (bind(server_socket, (struct sockaddr *) &server_address, sizeof(server_address)) == -1) {
        perror("bind");
        exit(1);
    }
}

/* Listen for incoming connections on the server socket */
void listen_for_connections(int server_socket) {
    /* Listen for incoming connections */
    if (listen(server_socket, MAX_CLIENTS) == -1) {
        perror("listen");
        exit(1);
    }
}

/* Accept an incoming connection on the server socket */
int accept_connection(int server_socket) {
    int client_socket;
    struct sockaddr_in client_address;
    socklen_t client_address_size;

    /* Accept an incoming connection */
    client_socket = accept(server_socket, (struct sockaddr *) &client_address, &client_address_size);

    /* Check if the connection was accepted successfully */
    if (client_socket == -1) {
        perror("accept");
        exit(1);
    }

    /* Return the client socket */
    return client_socket;
}

/* Send a message to the specified client socket */
void send_message(int client_socket, char *message) {
    /* Send the message to the client socket */
    if (send(client_socket, message, strlen(message), 0) == -1) {
        perror("send");
        exit(1);
    }
}

/* Receive a message from the specified client socket */
char *receive_message(int client_socket) {
    char *message;
    int message_size;

    /* Receive the message from the client socket */
    message_size = recv(client_socket, message, MAX_MESSAGE_SIZE, 0);

    /* Check if the message was received successfully */
    if (message_size == -1) {
        perror("recv");
        exit(1);
    }

    /* Return the message */
    return message;
}

/* Close the specified client socket */
void close_client_socket(int client_socket) {
    /* Close the client socket */
    if (close(client_socket) == -1) {
        perror("close");
        exit(1);
    }
}

/* Main function */
int main() {
    int server_socket, client_socket;
    char *message;

    /* Create a server socket */
    server_socket = create_server_socket();

    /* Bind the server socket to the specified port */
    bind_server_socket(server_socket, PORT);

    /* Listen for incoming connections on the server socket */
    listen_for_connections(server_socket);

    /* Accept an incoming connection on the server socket */
    client_socket = accept_connection(server_socket);

    /* Send a message to the client socket */
    message = "Hello from the server!";
    send_message(client_socket, message);

    /* Receive a message from the client socket */
    message = receive_message(client_socket);

    /* Print the message from the client socket */
    printf("Message from the client: %s\n", message);

    /* Close the client socket */
    close_client_socket(client_socket);

    /* Close the server socket */
    close(server_socket);

    return 0;
}