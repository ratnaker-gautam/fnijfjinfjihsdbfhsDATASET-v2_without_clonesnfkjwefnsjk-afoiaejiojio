//Falcon-180B DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>

#define MAX 100
#define PORT 8080

int main(int argc, char *argv[])
{
    int sockfd, newsockfd, valread, sd;
    struct sockaddr_in serv_addr, cli_addr;
    char buffer[MAX];
    int opt = 1;
    char *message = "Welcome to the airport baggage handling simulation!\n";

    sockfd = socket(AF_INET, SOCK_STREAM, 0);

    if (sockfd < 0)
        printf("socket failed\n");

    if (setsockopt(sockfd, SOL_SOCKET, SO_REUSEADDR | SO_REUSEPORT, &opt, sizeof(opt)))
        printf("setsockopt failed\n");

    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = INADDR_ANY;
    serv_addr.sin_port = htons(PORT);

    if (bind(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0)
        printf("bind failed\n");

    listen(sockfd, 5);

    while (1)
    {
        printf("Waiting for client to connect...\n");
        sd = accept(sockfd, (struct sockaddr *)&cli_addr, sizeof(cli_addr));
        printf("Client connected with IP address: %s and port: %d\n", inet_ntoa(cli_addr.sin_addr), ntohs(cli_addr.sin_port));

        send(sd, message, strlen(message), 0);

        while (1)
        {
            bzero(buffer, sizeof(buffer));
            valread = read(sd, buffer, MAX);
            if (valread <= 0)
                break;

            printf("Client message: %s\n", buffer);

            if (strcmp(buffer, "baggage claim") == 0)
            {
                printf("Baggage claim initiated.\n");
                break;
            }
        }

        close(sd);
    }

    close(sockfd);

    return 0;
}