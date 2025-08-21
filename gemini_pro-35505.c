//GEMINI-pro DATASET v1.0 Category: Client Server Application ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>

#define PORT_SERVER 8888
#define IP_SERVER "127.0.0.1"
#define MAX_BUF 1024

int main()
{
    // Create a socket for the client
    int sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd == -1)
    {
        perror("Error creating socket");
        exit(1);
    }

    // Set the server's address and port
    struct sockaddr_in serv_addr;
    memset(&serv_addr, 0, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_port = htons(PORT_SERVER);
    if (inet_pton(AF_INET, IP_SERVER, &serv_addr.sin_addr) <= 0)
    {
        perror("Error converting IP address");
        exit(1);
    }

    // Connect to the server
    if (connect(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0)
    {
        perror("Error connecting to server");
        exit(1);
    }

    // Send a message to the server
    char *msg = "Hello from the client!";
    int msg_len = strlen(msg);
    if (send(sockfd, msg, msg_len, 0) < 0)
    {
        perror("Error sending message to server");
        exit(1);
    }

    // Receive a message from the server
    char buf[MAX_BUF];
    int buf_len = recv(sockfd, buf, MAX_BUF, 0);
    if (buf_len < 0)
    {
        perror("Error receiving message from server");
        exit(1);
    }

    // Print the message from the server
    printf("Message from server: %s\n", buf);

    // Close the socket
    close(sockfd);

    return 0;
}