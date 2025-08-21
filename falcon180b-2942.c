//Falcon-180B DATASET v1.0 Category: TCP/IP Programming ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <netdb.h>

#define BUFFER_SIZE 1024

int main(int argc, char *argv[]) {
    int sockfd, newsockfd, portno, addrlen, con;
    struct sockaddr_in serv_addr, cli_addr;
    char buffer[BUFFER_SIZE];

    // Create socket
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd == 0) {
        perror("socket failed");
        exit(EXIT_FAILURE);
    }

    puts("Socket created");

    // Set the port number
    portno = 8080;

    // Set the server IP address
    memset(&serv_addr, '0', sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = INADDR_ANY;
    serv_addr.sin_port = htons(portno);

    // Bind the server address to the socket
    if (bind(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
        perror("bind failed");
        exit(EXIT_FAILURE);
    }

    puts("Binding done");

    // Listen for incoming connections
    if (listen(sockfd, 5) < 0) {
        perror("listen");
        exit(EXIT_FAILURE);
    }

    puts("Server is listening");

    // Accept a connection
    addrlen = sizeof(cli_addr);
    con = accept(sockfd, (struct sockaddr *)&cli_addr, &addrlen);
    if (con < 0) {
        perror("accept");
        exit(EXIT_FAILURE);
    }

    puts("Connection accepted");

    while (1) {
        // Receive data from client
        memset(buffer, '\0', BUFFER_SIZE);
        if ((recv(con, buffer, BUFFER_SIZE, 0)) <= 0) {
            perror("recv");
            exit(EXIT_FAILURE);
        }

        printf("Received data: %s", buffer);

        // Send data to client
        if ((send(con, buffer, strlen(buffer), 0)) < 0) {
            perror("send");
            exit(EXIT_FAILURE);
        }
    }

    close(sockfd);

    return 0;
}