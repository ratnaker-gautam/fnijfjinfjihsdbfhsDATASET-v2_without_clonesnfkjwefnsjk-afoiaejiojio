//MISTRAL-7B DATASET v1.0 Category: Socket programming ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <netdb.h>
#include <sys/socket.h>

#define PORT 8080
#define SERVER_ADDRESS "127.0.0.1"
#define BUFFER_SIZE 1024

int main(int argc, char const *argv[])
{
    int sockfd, new_sockfd;
    struct sockaddr_in server, client;
    const int opt = 1;
    int addrlen = sizeof(struct sockaddr_in);
    char buffer[BUFFER_SIZE];
    char message[100] = "Hello Sunshine!";

    // Create socket
    if ((sockfd = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
        perror("socket creation error");
        exit(EXIT_FAILURE);
    }

    puts("Socket created successfully!");

    // Set options on the socket
    if (setsockopt(sockfd, SOL_SOCKET, SO_REUSEADDR | SO_REUSEPORT, &opt, sizeof(opt))) {
        perror("setsockopt");
        exit(EXIT_FAILURE);
    }

    // Prepare the sockaddr_in structure
    server.sin_family = AF_INET;
    server.sin_addr.s_addr = inet_addr(SERVER_ADDRESS);
    server.sin_port = htons(PORT);

    // Bind the socket to the port
    if (bind(sockfd, (struct sockaddr *)&server, sizeof(server)) < 0) {
        perror("bind failed");
        exit(EXIT_FAILURE);
    }

    puts("Binding to the port succeeded!");

    // Listen for incoming connections
    listen(sockfd, 3);

    puts("Waiting for incoming connections...");

    // Accept an incoming connection
    if ((new_sockfd = accept(sockfd, (struct sockaddr *)&client, (socklen_t*)&addrlen)) < 0) {
        perror("accept");
        exit(EXIT_FAILURE);
    }

    puts("Connection accepted!");

    // Send a message to the client
    send(new_sockfd, message, strlen(message), 0);
    printf("Message sent to client: %s\n", message);

    // Receive a response from the client
    memset(buffer, 0, BUFFER_SIZE);
    recv(new_sockfd, buffer, BUFFER_SIZE, 0);
    printf("Response received from client: %s\n", buffer);

    // Close the sockets
    close(new_sockfd);
    close(sockfd);

    puts("Closed the connection.");

    return EXIT_SUCCESS;
}