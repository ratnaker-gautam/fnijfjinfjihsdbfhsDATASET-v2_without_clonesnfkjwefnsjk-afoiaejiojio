//Falcon-180B DATASET v1.0 Category: TCP/IP Programming ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <errno.h>

#define MAX 100

// Function to print error message
void error(char *message)
{
    perror(message);
    exit(1);
}

int main()
{
    int sockfd, newsockfd;
    struct sockaddr_in serv_addr, cli_addr;
    char buffer[MAX];
    int n, portno;

    // Create socket
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0)
        error("Socket failed");

    puts("Socket created");

    memset(&serv_addr, '0', sizeof(serv_addr));

    portno = 8080;
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = INADDR_ANY;
    serv_addr.sin_port = htons(portno);

    // Bind
    if (bind(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0)
        error("Bind failed");

    puts("Bind done");

    // Listen
    listen(sockfd, 5);
    puts("Server is listening");

    // Accept and receive until the buffer is full
    while (1)
    {
        puts("Waiting for connections...");
        memset(buffer, '\0', sizeof(buffer));
        n = recv(sockfd, buffer, MAX, 0);

        if (n <= 0)
        {
            error("Recv failed");
        }

        printf("Received string is : %s\n", buffer);

        // Send acknowledgment
        send(sockfd, "ACK", 4, 0);
    }

    close(sockfd);

    return 0;
}