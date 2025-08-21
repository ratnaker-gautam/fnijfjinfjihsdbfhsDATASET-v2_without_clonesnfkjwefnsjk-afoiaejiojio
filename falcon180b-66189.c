//Falcon-180B DATASET v1.0 Category: Building a HTTP Client ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <fcntl.h>
#include <errno.h>

int main()
{
    int sockfd;
    struct sockaddr_in server_addr;
    char *host = "www.example.com";
    char *port = "80";
    char *request = "GET / HTTP/1.1\r\nHost: www.example.com\r\nConnection: close\r\n\r\n";
    int len;
    char buffer[4096];

    // Create socket
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0)
    {
        printf("Error creating socket\n");
        return 1;
    }

    // Set up server address
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(atoi(port));
    inet_pton(AF_INET, host, &server_addr.sin_addr);

    // Connect to server
    if (connect(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0)
    {
        printf("Error connecting to server\n");
        return 2;
    }

    // Send request
    len = strlen(request);
    if (send(sockfd, request, len, 0) < 0)
    {
        printf("Error sending request\n");
        return 3;
    }

    // Receive response
    len = 0;
    while ((len < sizeof(buffer)) && (recv(sockfd, buffer + len, sizeof(buffer) - len, 0) > 0))
    {
        len += strlen(buffer + len);
    }
    buffer[len] = '\0';

    // Print response
    printf("Response:\n%s\n", buffer);

    // Close socket
    close(sockfd);

    return 0;
}