//Gemma-7B DATASET v1.0 Category: Network Ping Test ; Style: innovative
#include <stdio.h>
#include <netdb.h>
#include <unistd.h>
#include <stdlib.h>
#include <string.h>

#define SERVER_IP "192.168.1.1"
#define SERVER_PORT 8080

int main()
{

    int sockfd, err, flag = 0;
    struct sockaddr_in server_addr;
    char buffer[1024];
    char msg[256] = "Hello from client!";

    sockfd = socket(AF_INET, SOCK_STREAM, htons(SERVER_PORT));

    if (sockfd < 0)
    {
        perror("Error creating socket");
        exit(1);
    }

    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(SERVER_PORT);
    server_addr.sin_addr.s_addr = inet_addr(SERVER_IP);

    if (connect(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0)
    {
        perror("Error connecting to server");
        exit(1);
    }

    write(sockfd, msg, sizeof(msg));

    read(sockfd, buffer, 1024);

    if (strcmp(buffer, "Pong") == 0)
    {
        flag = 1;
    }

    close(sockfd);

    if (flag)
    {
        printf("Client: Received 'Pong' from server.\n");
    }
    else
    {
        printf("Client: No response from server.\n");
    }

    return 0;
}