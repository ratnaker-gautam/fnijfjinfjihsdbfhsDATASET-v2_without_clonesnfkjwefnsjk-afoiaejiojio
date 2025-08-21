//GEMINI-pro DATASET v1.0 Category: TCP/IP Programming ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define SERVER_PORT 6666

int main()
{
    // Init the socket
    int sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd == -1)
    {
        perror("socket failed");
        exit(EXIT_FAILURE);
    }

    // Set server address
    struct sockaddr_in server_addr;
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(SERVER_PORT);
    server_addr.sin_addr.s_addr = inet_addr("127.0.0.1");

    // Connect to server
    if (connect(sockfd, (struct sockaddr*)&server_addr, sizeof(server_addr)) == -1)
    {
        perror("connect failed");
        exit(EXIT_FAILURE);
    }

    // Send message to server
    char *msg = "Greetings from the Matrix!";
    if (send(sockfd, msg, strlen(msg), 0) == -1)
    {
        perror("send failed");
        exit(EXIT_FAILURE);
    }

    // Receive response from server
    char buf[1024];
    int n = recv(sockfd, buf, sizeof(buf), 0);
    if (n == -1)
    {
        perror("recv failed");
        exit(EXIT_FAILURE);
    }

    // Print response
    printf("Server response: %s\n", buf);

    // Close socket
    close(sockfd);
    return 0;
}