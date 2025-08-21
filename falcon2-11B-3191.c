//Falcon2-11B DATASET v1.0 Category: Client Server Application ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>

#define PORT 1234

int main(int argc, char *argv[])
{
    // Create socket
    int sockfd;
    if ((sockfd = socket(AF_INET, SOCK_STREAM, 0)) < 0)
    {
        perror("socket failed");
        exit(EXIT_FAILURE);
    }

    // Create a new sockaddr_in structure
    struct sockaddr_in serv_addr;
    memset((char *) &serv_addr, '0', sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = INADDR_ANY;
    serv_addr.sin_port = htons(PORT);

    // Connect to the server
    if (connect(sockfd, (struct sockaddr *) &serv_addr, sizeof(serv_addr)) < 0)
    {
        perror("connect failed");
        exit(EXIT_FAILURE);
    }

    // Send a message to the server
    char msg[1024];
    printf("Enter message: ");
    fgets(msg, sizeof(msg), stdin);
    send(sockfd, msg, strlen(msg), 0);

    // Receive the message from the server
    char buffer[1024];
    recv(sockfd, buffer, sizeof(buffer), 0);

    // Print the message
    printf("Received message: %s\n", buffer);

    // Close the connection
    close(sockfd);

    return 0;
}