//MISTRAL-7B DATASET v1.0 Category: Socket programming ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>

#define PORT 8080
#define BUFFER_SIZE 1024

int main(int argc, char *argv[]) {
    int sock = 0, valread;
    struct sockaddr_in serv_addr;
    char *hello = "Hello from client!";
    char buffer[BUFFER_SIZE] = {0};
    char greeting[BUFFER_SIZE] = {0};

    if (argc != 2) {
        printf("Usage: %s <server-ip-address>\n", argv[0]);
        return -1;
    }

    // Creating socket file descriptor
    if ((sock = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
        printf("Socket creation error\n");
        return -1;
    }

    // Setting up the server address
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_port = htons(PORT);

    // Convert IPv4 address from text to binary form
    if (inet_pton(AF_INET, argv[1], &serv_addr.sin_addr) <= 0) {
        printf("Invalid IP address / Address not supported\n");
        return -1;
    }

    // Connecting to the server
    if (connect(sock, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
        printf("Connection Failed\n");
        return -1;
    }

    // Sending a message to the server
    send(sock, hello, strlen(hello), 0);
    printf("Client: Message sent to server: %s\n", hello);

    // Receiving a greeting message from the server
    valread = recv(sock, buffer, BUFFER_SIZE, 0);
    printf("Client: Server responded: %s\n", buffer);

    // Copy the greeting message into greeting variable
    strncpy(greeting, buffer, strlen(buffer) + 1);

    // Printing the greeting message in a cheerful way
    printf("Client: Yippee! The server said: %s\n", greeting);

    // Closing the connection
    close(sock);

    // Exiting the program
    return 0;
}

// Server side code (omitted for brevity)
// This server code listens for incoming client connections, sends a greeting message and closes the connection.