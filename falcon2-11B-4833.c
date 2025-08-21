//Falcon2-11B DATASET v1.0 Category: Drone Remote Control ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <netdb.h>
#include <arpa/inet.h>

#define PORT 8888

int main()
{
    // Create socket
    int sockfd;
    struct sockaddr_in serv_addr;
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0)
    {
        perror("socket creation failed");
        return 1;
    }
    memset(&serv_addr, 0, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = INADDR_ANY;
    serv_addr.sin_port = htons(PORT);

    // Bind socket to localhost:PORT
    if (bind(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0)
    {
        perror("bind failed");
        return 1;
    }
    listen(sockfd, 5);

    // Accept client connection
    struct sockaddr_in client_addr;
    socklen_t client_addr_size = sizeof(client_addr);
    int client_sockfd = accept(sockfd, (struct sockaddr *)&client_addr, &client_addr_size);
    if (client_sockfd < 0)
    {
        perror("accept failed");
        return 1;
    }

    // Handle client commands
    while (1)
    {
        char command[100];
        int n = read(client_sockfd, command, sizeof(command));
        if (n <= 0)
            break;
        printf("%s\n", command);
        if (strcmp(command, "up") == 0)
        {
            write(client_sockfd, "UP", 3);
        }
        else if (strcmp(command, "down") == 0)
        {
            write(client_sockfd, "DOWN", 5);
        }
        else if (strcmp(command, "left") == 0)
        {
            write(client_sockfd, "LEFT", 5);
        }
        else if (strcmp(command, "right") == 0)
        {
            write(client_sockfd, "RIGHT", 6);
        }
        else if (strcmp(command, "back") == 0)
        {
            write(client_sockfd, "BACK", 5);
        }
        else if (strcmp(command, "forward") == 0)
        {
            write(client_sockfd, "FORWARD", 8);
        }
        else if (strcmp(command, "stop") == 0)
        {
            write(client_sockfd, "STOP", 5);
        }
        else
        {
            write(client_sockfd, "UNKNOWN COMMAND", 19);
        }
    }

    // Close socket
    close(sockfd);
    return 0;
}