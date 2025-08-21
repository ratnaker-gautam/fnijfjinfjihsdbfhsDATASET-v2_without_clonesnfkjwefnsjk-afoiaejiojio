//Falcon-180B DATASET v1.0 Category: Networking ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>

void error_handling(char *message){
    perror(message);
    exit(1);
}

int main(){
    int sockfd, newsockfd, portno;
    struct sockaddr_in serv_addr, cli_addr;
    char buffer[1024];
    int n;

    // Create socket
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0)
        error_handling("Socket failed");

    // Set up server address structure
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = INADDR_ANY;
    serv_addr.sin_port = htons(8080);

    // Bind
    if (bind(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0)
        error_handling("Bind failed");

    // Listen
    listen(sockfd, 3);

    // Accept
    cli_addr.sin_family = AF_INET;
    cli_addr.sin_addr.s_addr = INADDR_ANY;
    cli_addr.sin_port = htons(8080);

    socklen_t addr_size = sizeof(cli_addr);
    newsockfd = accept(sockfd, (struct sockaddr *)&cli_addr, &addr_size);
    if (newsockfd < 0)
        error_handling("Accept failed");

    printf("Connection established with client\n");

    // Send data to client
    send(newsockfd, "Server is ready to receive data\n", strlen("Server is ready to receive data\n"), 0);

    // Receive data from client
    bzero(buffer, 1024);
    n = recv(newsockfd, buffer, 1024, 0);
    if (n < 0)
        error_handling("Receive failed");

    printf("Received data from client: %s\n", buffer);

    // Close sockets
    close(newsockfd);
    close(sockfd);
    return 0;
}