//Falcon2-11B DATASET v1.0 Category: Client Server Application ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <netdb.h>
#include <errno.h>
#include <pthread.h>
#include <arpa/inet.h>

// Structure for a client connection
struct client {
    int sockfd;
    char *host;
    char *port;
};

// Function to establish a connection with the server
int connect_to_server(struct client *client) {
    int sockfd;
    struct sockaddr_in serv_addr;
    int len = sizeof(serv_addr);
    if ((sockfd = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
        printf("ERROR: Could not open socket\n");
        return -1;
    }

    // Assigning IP address and port to the server
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_port = htons(atoi(client->port));
    serv_addr.sin_addr.s_addr = inet_addr(client->host);

    // Connecting to the server
    if (connect(sockfd, (struct sockaddr *)&serv_addr, len) < 0) {
        printf("ERROR: Connection Failed\n");
        return -1;
    }

    // If connection is successful, return the socket file descriptor
    return sockfd;
}

// Function to send a message to the server
int send_message(int sockfd, char *message) {
    int n = write(sockfd, message, strlen(message));
    if (n == -1) {
        printf("ERROR: Could not send message\n");
        return -1;
    }

    // If message is sent successfully, return 0
    return 0;
}

// Function to receive a message from the server
int receive_message(int sockfd, char *message, int size) {
    int n = read(sockfd, message, size);
    if (n == -1) {
        printf("ERROR: Could not receive message\n");
        return -1;
    }

    // If message is received successfully, return 0
    return 0;
}

// Main function
int main() {
    // Creating a client structure
    struct client client;
    client.sockfd = -1;

    // Assigning IP address and port to the server
    client.host = "127.0.0.1";
    client.port = "8080";

    // Creating a socket for the client
    client.sockfd = connect_to_server(&client);
    if (client.sockfd < 0) {
        printf("ERROR: Could not connect to the server\n");
        return -1;
    }

    // Sending a message to the server
    char message[] = "Hello Server!\n";
    int n = send_message(client.sockfd, message);
    if (n < 0) {
        printf("ERROR: Could not send message\n");
        return -1;
    }

    // Receiving a message from the server
    char received_message[256];
    int m = receive_message(client.sockfd, received_message, sizeof(received_message));
    if (m < 0) {
        printf("ERROR: Could not receive message\n");
        return -1;
    }

    // Printing the received message
    printf("Received Message: %s\n", received_message);

    // Closing the socket
    close(client.sockfd);

    return 0;
}