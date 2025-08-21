//Falcon2-11B DATASET v1.0 Category: Networking ; Style: immersive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>

#define SERVER_IP "127.0.0.1"
#define SERVER_PORT 8080

// Structure to hold connection details
typedef struct {
    struct sockaddr_in address;
    char message[256];
} Connection;

// Function to establish a connection and send a message
void connectAndSend(Connection *conn) {
    // Create a socket
    int socketFD = socket(AF_INET, SOCK_STREAM, 0);
    if (socketFD == -1) {
        perror("Error creating socket");
        exit(1);
    }

    // Set up the address
    conn->address.sin_family = AF_INET;
    conn->address.sin_port = htons(SERVER_PORT);
    if (inet_pton(AF_INET, SERVER_IP, &conn->address.sin_addr) <= 0) {
        perror("Error setting up address");
        exit(1);
    }

    // Connect to the server
    if (connect(socketFD, (struct sockaddr *)&conn->address, sizeof(conn->address)) == -1) {
        perror("Error connecting to server");
        exit(1);
    }

    // Send the message
    if (send(socketFD, conn->message, strlen(conn->message), 0) == -1) {
        perror("Error sending message");
        exit(1);
    }

    // Close the connection
    close(socketFD);
}

// Main function
int main() {
    // Create a connection
    Connection conn;
    strcpy(conn.message, "Hello, server!");

    // Establish a connection and send the message
    connectAndSend(&conn);

    return 0;
}