//MISTRAL-7B DATASET v1.0 Category: Socket programming ; Style: energetic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <netinet/in.h>

#define PORT 8080
#define BUFFER_SIZE 1024

void die(const char *msg) {
    perror(msg);
    exit(1);
}

int main() {
    int sockfd, new_sockfd, read_size;
    struct sockaddr_in server_addr, client_addr;
    char buffer[BUFFER_SIZE] = {0};

    // Socket creation and validation
    if ((sockfd = socket(AF_INET, SOCK_STREAM, 0)) == 0) {
        die("socket failed");
    }

    printf("Socket created\n");

    // Prepare the sockaddr_in structure
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(PORT);

    // Bind the socket to the specified port
    if (bind(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        die("bind failed");
    }

    printf("Bind done\n");

    // Listen for incoming connections
    listen(sockfd, 3);

    printf("Waiting for incoming connections...\n");

    // Accept a connection, connection is blocked before it returns
    if ((new_sockfd = accept(sockfd, (struct sockaddr *)&client_addr, (socklen_t*)&read_size)) < 0) {
        die("accept failed");
    }

    printf("Connection from: %s:%d\n", inet_ntoa(client_addr.sin_addr), ntohs(client_addr.sin_port));

    // Read the message from client and send a response
    read_size = recv(new_sockfd, buffer, BUFFER_SIZE, 0);
    if (read_size < 0) {
        die("recv failed");
    }

    printf("Client message: %s\n", buffer);

    // Create response message
    memset(buffer, 'M', strlen(buffer));
    strcat(buffer, "essage Received!");

    // Send response message to client
    send(new_sockfd, buffer, strlen(buffer), 0);
    printf("Message sent to client\n");

    // Close the socket connection
    close(new_sockfd);
    close(sockfd);

    printf("Connection closed\n");

    return 0;
}