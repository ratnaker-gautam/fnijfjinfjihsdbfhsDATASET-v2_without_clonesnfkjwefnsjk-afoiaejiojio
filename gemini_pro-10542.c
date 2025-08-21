//GEMINI-pro DATASET v1.0 Category: Simple HTTP Proxy ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <fcntl.h>

#define PORT 80
#define BUFSIZE 1024

typedef struct
{
    int fd;
    struct sockaddr_in addr;
    char buf[BUFSIZE];
    int buflen;
} client_t;

void handle_client(client_t *client)
{
    int nbytes;
    while ((nbytes = read(client->fd, client->buf, BUFSIZE)) > 0)
    {
        client->buflen = nbytes;
        // Parse the HTTP request and extract the hostname and path
        char *hostname, *path;
        sscanf(client->buf, "GET %s HTTP/1.1\r\nHost: %s\r\n", path, hostname);

        // Create a socket to connect to the remote server
        int sockfd = socket(AF_INET, SOCK_STREAM, 0);
        if (sockfd < 0)
        {
            perror("socket");
            return;
        }

        struct sockaddr_in server_addr;
        server_addr.sin_family = AF_INET;
        server_addr.sin_port = htons(PORT);
        server_addr.sin_addr.s_addr = inet_addr(hostname);

        // Connect to the remote server
        if (connect(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0)
        {
            perror("connect");
            close(sockfd);
            return;
        }

        // Send the HTTP request to the remote server
        if (write(sockfd, client->buf, client->buflen) < 0)
        {
            perror("write");
            close(sockfd);
            return;
        }

        // Read the response from the remote server
        char buf[BUFSIZE];
        while ((nbytes = read(sockfd, buf, BUFSIZE)) > 0)
        {
            // Write the response to the client
            if (write(client->fd, buf, nbytes) < 0)
            {
                perror("write");
                close(sockfd);
                return;
            }
        }

        // Close the connection to the remote server
        close(sockfd);
    }

    // Close the connection to the client
    close(client->fd);
}

int main()
{
    int sockfd, newsockfd, maxfd;
    fd_set readfds;
    struct timeval timeout;

    // Create a socket to listen for incoming connections
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0)
    {
        perror("socket");
        return 1;
    }

    // Set the socket to non-blocking mode
    fcntl(sockfd, F_SETFL, fcntl(sockfd, F_GETFL, 0) | O_NONBLOCK);

    // Bind the socket to the specified port
    struct sockaddr_in addr;
    addr.sin_family = AF_INET;
    addr.sin_port = htons(PORT);
    addr.sin_addr.s_addr = INADDR_ANY;
    if (bind(sockfd, (struct sockaddr *)&addr, sizeof(addr)) < 0)
    {
        perror("bind");
        return 1;
    }

    // Start listening for incoming connections
    if (listen(sockfd, 10) < 0)
    {
        perror("listen");
        return 1;
    }

    // Initialize the file descriptor set
    maxfd = sockfd;
    FD_ZERO(&readfds);
    FD_SET(sockfd, &readfds);

    // Main event loop
    while (1)
    {
        // Set the timeout
        timeout.tv_sec = 1;
        timeout.tv_usec = 0;

        // Select the ready file descriptors
        int nfds = select(maxfd + 1, &readfds, NULL, NULL, &timeout);
        if (nfds < 0)
        {
            perror("select");
            continue;
        }

        // Handle new incoming connections
        if (FD_ISSET(sockfd, &readfds))
        {
            struct sockaddr_in client_addr;
            socklen_t client_addrlen = sizeof(client_addr);
            newsockfd = accept(sockfd, (struct sockaddr *)&client_addr, &client_addrlen);
            if (newsockfd < 0)
            {
                perror("accept");
                continue;
            }

            // Add the new file descriptor to the set
            FD_SET(newsockfd, &readfds);
            if (newsockfd > maxfd)
                maxfd = newsockfd;

            // Create a new client object
            client_t *client = malloc(sizeof(client_t));
            client->fd = newsockfd;
            client->addr = client_addr;
        }

        // Handle data from existing clients
        for (int i = sockfd + 1; i <= maxfd; i++)
        {
            if (FD_ISSET(i, &readfds))
            {
                client_t *client = (client_t *)i;
                handle_client(client);
            }
        }
    }

    // Close the listening socket
    close(sockfd);

    return 0;
}