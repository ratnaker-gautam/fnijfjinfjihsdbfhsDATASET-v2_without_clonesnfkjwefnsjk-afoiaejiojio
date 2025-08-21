//Gemma-7B DATASET v1.0 Category: Building a SMTP Client ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <netdb.h>
#include <sys/socket.h>
#include <unistd.h>

#define MAX_MSG_SIZE 1024

int main() {
    int sockfd, port, len, i;
    char buf[MAX_MSG_SIZE];
    struct sockaddr_in serv_addr;
    char msg[MAX_MSG_SIZE];

    // Open a socket
    sockfd = socket(AF_INET, SOCK_STREAM, htons(25));
    if (sockfd < 0) {
        perror("Error opening socket");
        exit(1);
    }

    // Define the server address
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_port = htons(port);
    serv_addr.sin_addr.s_addr = inet_addr("localhost");

    // Connect to the server
    len = connect(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr));
    if (len < 0) {
        perror("Error connecting to server");
        exit(1);
    }

    // Send a message
    printf("Enter your message: ");
    fgets(msg, MAX_MSG_SIZE, stdin);

    write(sockfd, msg, strlen(msg) + 1);

    // Receive a message
    read(sockfd, buf, MAX_MSG_SIZE);

    // Print the message
    printf("Received message: %s\n", buf);

    // Close the socket
    close(sockfd);

    return 0;
}