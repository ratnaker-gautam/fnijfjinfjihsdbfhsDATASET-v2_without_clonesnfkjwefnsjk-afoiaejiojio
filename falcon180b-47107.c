//Falcon-180B DATASET v1.0 Category: TCP/IP Programming ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <sys/time.h>

int main(int argc, char *argv[]) {
    int sockfd, newsockfd, portno, clilen, i, valread, sd;
    struct sockaddr_in serv_addr, cli_addr;
    char buffer[10000];
    struct timeval timeout;

    // Create socket
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        printf("Error : Could not create socket \n");
        exit(0);
    }

    puts("Socket created");

    // Set timeout for select()
    timeout.tv_sec = 5;
    timeout.tv_usec = 0;

    setsockopt(sockfd, SOL_SOCKET, SO_RCVTIMEO, (char *)&timeout,
               sizeof(timeout));

    // Set the server address
    portno = 8080;
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = INADDR_ANY;
    serv_addr.sin_port = htons(portno);

    // Bind the server address
    if (bind(sockfd, (struct sockaddr *)&serv_addr,
             sizeof(serv_addr)) < 0) {
        printf("Error : Could not bind \n");
        exit(0);
    }

    puts("Socket bind complete");

    // Listen for incoming connections
    if (listen(sockfd, 3) < 0) {
        printf("Error : Could not listen \n");
        exit(0);
    }

    puts("Socket now listening");

    // Accept an incoming connection
    clilen = sizeof(cli_addr);
    newsockfd = accept(sockfd, (struct sockaddr *)&cli_addr, &clilen);
    if (newsockfd < 0) {
        printf("Error : Could not accept \n");
        exit(0);
    }

    puts("Connection accepted");

    // Send a string to the client
    send(newsockfd, "Hello from the server", 23, 0);

    // Receive a string from the client
    valread = read(newsockfd, buffer, 10000);
    if (valread < 0) {
        printf("Error : Could not read \n");
        exit(0);
    }

    printf("Received string: %s", buffer);

    // Close the socket
    close(newsockfd);
    close(sockfd);

    puts("Socket closed");

    return 0;
}