//MISTRAL-7B DATASET v1.0 Category: Socket programming ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/types.h>
#include <sys/socket.h>

#define PORT 8080
#define BUFFER_SIZE 1024

int main(int argc, char *argv[]) {
    int sockfd, new_sockfd, read_size;
    struct sockaddr_in server_addr, client_addr;
    char buffer[BUFFER_SIZE];

    // Creating socket file descriptor
    if ((sockfd = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
        perror("socket creation error");
        return -1;
    }

    // Preparing the sockaddr_in structure
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(PORT);

    // Binding the socket to the port
    if (bind(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("bind failed");
        return -1;
    }

    // Listening for incoming connections
    listen(sockfd, 3);

    // Accepting a connection
    if ((new_sockfd = accept(sockfd, (struct sockaddr *)&client_addr, NULL)) < 0) {
        perror("accept failed");
        return -1;
    }

    printf("Connected to the knight at %s:%d\n", inet_ntoa(client_addr.sin_addr), ntohs(client_addr.sin_port));

    // Reading data from the socket in a loop
    while ((read_size = recv(new_sockfd, buffer, BUFFER_SIZE, 0)) > 0) {
        printf("Received: %s\n", buffer);
        // Send a medieval greeting back to the client
        send(new_sockfd, "Hail, noble knight! Thy message hath reached the Castle.\n", 43, 0);
        memset(buffer, 0, BUFFER_SIZE);
    }

    // Closing the socket
    close(new_sockfd);
    close(sockfd);

    return 0;
}