//Falcon2-11B DATASET v1.0 Category: Interprocess communication ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <string.h>
#include <arpa/inet.h>

#define MAX_BUFF_SIZE 1024

int main() {
    pid_t childpid;
    int sockfd, n;
    char buffer[MAX_BUFF_SIZE];
    char *command = "whoami";

    // Create a socket
    sockfd = socket(AF_INET, SOCK_STREAM, 0);

    // Create a server address
    struct sockaddr_in server_address;
    server_address.sin_family = AF_INET;
    server_address.sin_addr.s_addr = INADDR_ANY;
    server_address.sin_port = htons(8080);

    // Bind the socket to the address
    if (bind(sockfd, (struct sockaddr *)&server_address, sizeof(server_address)) == -1) {
        perror("bind");
        exit(EXIT_FAILURE);
    }

    // Listen for incoming connections
    listen(sockfd, 5);

    // Accept a connection
    sockfd = accept(sockfd, NULL, NULL);

    // Send the command to the client
    send(sockfd, command, strlen(command), 0);

    // Receive the response from the client
    n = recv(sockfd, buffer, MAX_BUFF_SIZE, 0);

    // Print the response
    printf("Response from client: %s\n", buffer);

    // Close the socket
    close(sockfd);

    return 0;
}