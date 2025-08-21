//Falcon2-11B DATASET v1.0 Category: Mailing list manager ; Style: Romeo and Juliet
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 8080
#define MAX_CLIENTS 5
#define MAX_MSG_SIZE 100

int main()
{
    // Create a socket
    int sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0)
    {
        perror("socket failed");
        exit(EXIT_FAILURE);
    }

    // Prepare the server's address structure
    struct sockaddr_in serv_addr;
    bzero((char *) &serv_addr, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = INADDR_ANY;
    serv_addr.sin_port = htons(PORT);

    // Bind the socket to the server's address
    if (bind(sockfd, (struct sockaddr *) &serv_addr, sizeof(serv_addr)) < 0)
    {
        perror("bind failed");
        exit(EXIT_FAILURE);
    }

    // Listen for connections
    listen(sockfd, MAX_CLIENTS);

    // Accept a connection
    int new_socket = accept(sockfd, NULL, NULL);
    if (new_socket < 0)
    {
        perror("accept failed");
        exit(EXIT_FAILURE);
    }

    // Create a buffer to hold messages
    char buffer[MAX_MSG_SIZE];

    // Read messages from the client
    while (1)
    {
        bzero(buffer, MAX_MSG_SIZE);
        int num_bytes = recv(new_socket, buffer, MAX_MSG_SIZE, 0);
        if (num_bytes < 0)
        {
            perror("recv failed");
            exit(EXIT_FAILURE);
        }

        printf("Message received: %s\n", buffer);

        // Reply to the client
        send(new_socket, "Message received!", strlen("Message received!"), 0);
    }

    close(new_socket);
    close(sockfd);

    return 0;
}