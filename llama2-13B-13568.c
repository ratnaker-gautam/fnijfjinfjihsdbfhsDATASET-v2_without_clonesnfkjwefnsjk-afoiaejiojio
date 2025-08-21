//LLAMA2-13B DATASET v1.0 Category: Socket programming ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define MAX_CLIENT_LENGTH 1024
#define MAX_SERVER_LENGTH 2048

// Declare our socketeer struct, because why not?
struct socketeer {
    int sock;
    char name[MAX_CLIENT_LENGTH];
};

// Function to create a socket, because why not?
int create_socket() {
    int sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("Oh noes, socket creation failed!");
        return -1;
    }
    return sock;
}

// Function to connect to a server, because why not?
int connect_to_server(struct socketeer *client, char *server_address) {
    if (client->sock == -1) {
        perror("Whoops, can't connect to the server without a socket!");
        return -1;
    }
    if (connect(client->sock, (struct sockaddr *)server_address, sizeof(struct sockaddr)) < 0) {
        perror("Oh dear, connection failed!");
        return -1;
    }
    return 0;
}

// Function to send a message to the server, because why not?
int send_message(struct socketeer *client, char *message) {
    if (client->sock == -1) {
        perror("Oops, can't send message without a socket!");
        return -1;
    }
    if (send(client->sock, message, strlen(message), 0) < 0) {
        perror("Oh noes, sending message failed!");
        return -1;
    }
    return 0;
}

// Function to receive a message from the server, because why not?
int receive_message(struct socketeer *client, char *message) {
    if (client->sock == -1) {
        perror("Uh oh, can't receive message without a socket!");
        return -1;
    }
    if (recv(client->sock, message, MAX_SERVER_LENGTH, 0) < 0) {
        perror("Oh my, receiving message failed!");
        return -1;
    }
    return 0;
}

int main() {
    // Create a socket, because why not?
    int sock = create_socket();
    if (sock < 0) {
        perror("Oh noes, socket creation failed!");
        return 1;
    }

    // Set up our socketeer struct, because why not?
    struct socketeer client;
    client.sock = sock;
    client.name[0] = '\0';

    // Connect to the server, because why not?
    char server_address[] = "127.0.0.1:8080";
    if (connect_to_server(&client, server_address) < 0) {
        perror("Oh dear, connection failed!");
        return 1;
    }

    // Send a message to the server, because why not?
    char message[] = "Hello, server!";
    if (send_message(&client, message) < 0) {
        perror("Oh noes, sending message failed!");
        return 1;
    }

    // Receive a message from the server, because why not?
    char server_message[MAX_SERVER_LENGTH];
    if (receive_message(&client, server_message) < 0) {
        perror("Oh my, receiving message failed!");
        return 1;
    }

    // Print the received message, because why not?
    printf("Received message from server: %s\n", server_message);

    // Close the socket, because why not?
    close(sock);

    return 0;
}