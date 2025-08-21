//Falcon2-11B DATASET v1.0 Category: Building a POP3 Client ; Style: shocked
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

int main(int argc, char *argv[])
{
    int sockfd, portno, n;
    struct sockaddr_in serv_addr;
    char buffer[256];
    char username[64];
    char password[64];

    // Initialize socket
    if ((sockfd = socket(AF_INET, SOCK_STREAM, 0)) == -1)
    {
        perror("ERROR opening socket");
        exit(1);
    }

    // Fill in the server address
    bzero((char *) &serv_addr, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_port = htons(110);
    if (inet_pton(AF_INET, "127.0.0.1", &serv_addr.sin_addr) <= 0)
    {
        perror("ERROR, can't resolve\n");
        exit(1);
    }

    // Connect to the server
    if (connect(sockfd, (struct sockaddr *) &serv_addr, sizeof(serv_addr)) < 0)
    {
        perror("ERROR connecting\n");
        exit(1);
    }

    // Prompt for username and password
    printf("Enter your username: ");
    fgets(username, sizeof(username), stdin);
    username[strcspn(username, "\n")] = '\0';

    printf("Enter your password: ");
    fgets(password, sizeof(password), stdin);
    password[strcspn(password, "\n")] = '\0';

    // Send username and password to the server
    bzero(buffer, sizeof(buffer));
    strcpy(buffer, username);
    n = send(sockfd, buffer, strlen(buffer), 0);
    if (n < 0)
    {
        perror("ERROR sending username");
        exit(1);
    }

    bzero(buffer, sizeof(buffer));
    strcpy(buffer, password);
    n = send(sockfd, buffer, strlen(buffer), 0);
    if (n < 0)
    {
        perror("ERROR sending password");
        exit(1);
    }

    // Receive server response
    bzero(buffer, sizeof(buffer));
    n = recv(sockfd, buffer, sizeof(buffer), 0);
    if (n <= 0)
    {
        perror("ERROR receiving response");
        exit(1);
    }

    printf("%s", buffer);

    // Close socket
    close(sockfd);

    return 0;
}