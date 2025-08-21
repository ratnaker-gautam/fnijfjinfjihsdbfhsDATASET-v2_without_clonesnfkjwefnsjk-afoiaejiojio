//Gemma-7B DATASET v1.0 Category: Building a POP3 Client ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <netdb.h>
#include <unistd.h>

#define PORT 587

int main()
{
    // The world is ending, so let's just get some email
    // (and pretend to be tough)
    char *hostname = "TheLastHope";
    char *username = "RagedOne";
    char *password = "NoHope";
    char *message = "Testing... 123";

    // Set up the socket
    int sockfd = socket(AF_INET, SOCK_STREAM, htons(PORT));
    if (sockfd == -1)
    {
        perror("Socket error");
        exit(1);
    }

    // Connect to the server
    struct sockaddr_in server_addr;
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(PORT);
    if (connect(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1)
    {
        perror("Connection error");
        exit(1);
    }

    // Send the email
    char buf[1024];
    sprintf(buf, "EHLO %s\n", hostname);
    send(sockfd, buf, strlen(buf), 0);

    sprintf(buf, "AUTH USER %s\n", username);
    send(sockfd, buf, strlen(buf), 0);

    sprintf(buf, "AUTH PASS %s\n", password);
    send(sockfd, buf, strlen(buf), 0);

    sprintf(buf, "MAIL FROM %s\n", username);
    send(sockfd, buf, strlen(buf), 0);

    sprintf(buf, "RCPT TO %s\n", hostname);
    send(sockfd, buf, strlen(buf), 0);

    sprintf(buf, "DATA\n%s\n. \n", message);
    send(sockfd, buf, strlen(buf), 0);

    // Close the socket
    close(sockfd);

    // The world is ending, but at least we got our email
    printf("Email sent!\n");

    return 0;
}