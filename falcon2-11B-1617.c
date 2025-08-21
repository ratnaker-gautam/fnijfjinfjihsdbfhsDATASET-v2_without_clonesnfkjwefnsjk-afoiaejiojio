//Falcon2-11B DATASET v1.0 Category: Network Ping Test ; Style: Claude Shannon
#include <stdio.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <netinet/in.h>
#include <unistd.h>
#include <stdlib.h>
#include <string.h>
#include <netdb.h>

int main()
{
    // Create a socket
    int sockfd;
    if ((sockfd = socket(AF_INET, SOCK_STREAM, 0)) == -1)
    {
        printf("Error: Failed to create socket\n");
        return 1;
    }

    // Set up the destination address and port number
    struct sockaddr_in serv_addr;
    memset(&serv_addr, 0, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_port = htons(80);
    serv_addr.sin_addr.s_addr = inet_addr("8.8.8.8");

    // Connect to the server
    if (connect(sockfd, (struct sockaddr*)&serv_addr, sizeof(serv_addr)) == -1)
    {
        printf("Error: Failed to connect to server\n");
        return 1;
    }

    // Send a request to the server
    char buf[1024];
    memset(buf, 0, sizeof(buf));
    strcpy(buf, "GET / HTTP/1.1\r\nHost: google.com\r\n\r\n");
    send(sockfd, buf, strlen(buf), 0);

    // Receive the response from the server
    char response[1024];
    memset(response, 0, sizeof(response));
    if (recv(sockfd, response, sizeof(response), 0) < 0)
    {
        printf("Error: Failed to receive response from server\n");
        return 1;
    }

    // Print the response
    printf("Response: %s\n", response);

    // Close the socket
    close(sockfd);

    return 0;
}