//GEMINI-pro DATASET v1.0 Category: TCP/IP Programming ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>

#define PORT 8080

int main()
{
    int sockfd;
    struct sockaddr_in servaddr, cliaddr;
    char buffer[1024];

    /* Initialize paranoia safety checks */
    if ((sockfd = socket(AF_INET, SOCK_STREAM, 0)) < 0)
    {
        perror("Error creating socket");
        exit(EXIT_FAILURE);
    }
    memset(&servaddr, 0, sizeof(servaddr));
    memset(&cliaddr, 0, sizeof(cliaddr));

    /* Populate the server address structure */
    servaddr.sin_family = AF_INET;
    servaddr.sin_addr.s_addr = INADDR_ANY;
    servaddr.sin_port = htons(PORT);

    /* Bind the socket to the server address */
    int opt = 1;
    if (setsockopt(sockfd, SOL_SOCKET, SO_REUSEADDR | SO_REUSEPORT, &opt, sizeof(opt)))
    {
        perror("Error setting socket options");
        exit(EXIT_FAILURE);
    }
    if (bind(sockfd, (struct sockaddr *)&servaddr, sizeof(servaddr)) < 0)
    {
        perror("Error binding socket to address");
        exit(EXIT_FAILURE);
    }

    /* Listen for incoming connections */
    if (listen(sockfd, 5) < 0)
    {
        perror("Error listening for connections");
        exit(EXIT_FAILURE);
    }

    int connfd;
    socklen_t len = sizeof(cliaddr);

    /* Accept the first incoming connection */
    while ((connfd = accept(sockfd, (struct sockaddr *)&cliaddr, &len)) < 0)
    {
        perror("Error accepting connection");
    }

    /* Read the incoming message */
    int nread;
    while ((nread = read(connfd, buffer, sizeof(buffer) - 1)) > 0)
    {
        /* Null-terminate the message */
        buffer[nread] = '\0';

        /* Perform paranoia safety checks */
        if (strlen(buffer) > 1023)
        {
            printf("Error: Message too long\n");
            close(connfd);
            exit(EXIT_FAILURE);
        }

        /* Print the received message */
        printf("Received message: %s\n", buffer);

        /* Write the response message */
        char *response = "Hello from the server";
        if (write(connfd, response, strlen(response)) < 0)
        {
            perror("Error writing response");
            close(connfd);
            exit(EXIT_FAILURE);
        }
    }

    /* Close the connection */
    close(connfd);

    return 0;
}