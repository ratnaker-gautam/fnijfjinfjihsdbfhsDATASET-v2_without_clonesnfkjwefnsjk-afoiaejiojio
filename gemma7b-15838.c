//Gemma-7B DATASET v1.0 Category: Network Ping Test ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <netdb.h>
#include <sys/socket.h>
#include <unistd.h>

#define SERVER_IP "192.168.1.10"
#define SERVER_PORT 8080

int main()
{
    int sockfd, err, i;
    struct sockaddr_in server_addr;
    char buf[1024];

    // Socket creation
    sockfd = socket(AF_INET, SOCK_STREAM, htons(6));

    // Server address and port setup
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(SERVER_PORT);
    inet_pton(AF_INET, SERVER_IP, &server_addr.sin_addr);

    // Connection attempt
    err = connect(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr));

    // Check for connection success
    if (err)
    {
        perror("Error connecting to server");
        exit(1);
    }

    // Sending and receiving data
    for (i = 0; i < 10; i++)
    {
        printf("Client: Sending data...\n");
        sprintf(buf, "Hello, server! Message from client %d", i);
        write(sockfd, buf, sizeof(buf));

        printf("Client: Receiving data...\n");
        read(sockfd, buf, sizeof(buf));
        printf("Client: Received data: %s\n", buf);
    }

    // Closing the socket
    close(sockfd);

    return 0;
}