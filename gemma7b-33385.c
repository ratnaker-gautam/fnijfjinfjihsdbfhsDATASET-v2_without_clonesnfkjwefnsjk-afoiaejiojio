//Gemma-7B DATASET v1.0 Category: Intrusion detection system ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netdb.h>

#define SERVER_PORT 8080
#define BUFFER_SIZE 1024

int main()
{
    int sockfd, newsockfd, portno, pid;
    char buffer[BUFFER_SIZE];
    struct sockaddr_in serv_addr, cli_addr;

    // Bind to the server port
    sockfd = socket(AF_INET, SOCK_STREAM, htons(SERVER_PORT));
    if (sockfd < 0)
    {
        perror("Error binding socket");
        exit(1);
    }

    // Listen for client connections
    listen(sockfd, 10);

    // Accept client connection
    newsockfd = accept(sockfd, (struct sockaddr *)&cli_addr, NULL);
    if (newsockfd < 0)
    {
        perror("Error accepting connection");
        exit(1);
    }

    // Get client message
    recv(newsockfd, buffer, BUFFER_SIZE, 0);

    // Check for suspicious activity
    if (strcmp(buffer, "hacker") == 0)
    {
        // Trigger alarm
        system("play alarm.wav");

        // Log the intrusion
        FILE *fp = fopen("intrusion.log", "a");
        fprintf(fp, "%s %s\n", buffer, time(NULL));
        fclose(fp);

        // Close client connection
        close(newsockfd);
        exit(1);
    }

    // Close client connection
    close(newsockfd);

    return 0;
}