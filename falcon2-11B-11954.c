//Falcon2-11B DATASET v1.0 Category: Networking ; Style: Sherlock Holmes
#include <stdio.h>
#include <string.h>
#include <netdb.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <sys/types.h>

#define PORT 12345

int main()
{
    int sockfd, numBytes;
    struct sockaddr_in serverAddr;

    // Creating socket
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd == -1)
    {
        perror("Socket creation failed");
        return 1;
    }

    // Assigning server address
    serverAddr.sin_family = AF_INET;
    serverAddr.sin_port = htons(PORT);
    serverAddr.sin_addr.s_addr = inet_addr("127.0.0.1");

    // Connecting to the server
    if (connect(sockfd, (struct sockaddr *)&serverAddr, sizeof(serverAddr)) < 0)
    {
        perror("Connection Failed");
        return 1;
    }

    // Sending message
    char message[] = "Hello, world!";
    numBytes = send(sockfd, message, strlen(message), 0);
    if (numBytes < 0)
    {
        perror("Send Failed");
        return 1;
    }

    // Receiving response
    numBytes = recv(sockfd, message, sizeof(message), 0);
    if (numBytes < 0)
    {
        perror("Receive Failed");
        return 1;
    }

    // Displaying response
    printf("Received: %s\n", message);

    // Closing socket
    close(sockfd);

    return 0;
}