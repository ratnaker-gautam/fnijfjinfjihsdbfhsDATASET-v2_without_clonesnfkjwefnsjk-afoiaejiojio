//GEMINI-pro DATASET v1.0 Category: Building a IMAP Client ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <sys/socket.h>
#include <netinet/in.h>

int main()
{
    // Socket descriptor
    int sockfd;

    // Server address
    struct sockaddr_in servaddr;

    // Buffer for receiving data
    char recvbuffer[1024];

    // Create a socket
    if ((sockfd = socket(AF_INET, SOCK_STREAM, 0)) < 0)
    {
        perror("socket");
        return EXIT_FAILURE;
    }

    // Set server address
    memset(&servaddr, 0, sizeof(servaddr));
    servaddr.sin_family = AF_INET;
    servaddr.sin_port = htons(993);
    servaddr.sin_addr.s_addr = INADDR_ANY;

    // Connect to the server
    if (connect(sockfd, (struct sockaddr *)&servaddr, sizeof(servaddr)) < 0)
    {
        perror("connect");
        return EXIT_FAILURE;
    }

    // Send login command
    char login_command[1024];
    snprintf(login_command, sizeof(login_command), "LOGIN username password\r\n");
    if (send(sockfd, login_command, strlen(login_command), 0) < 0)
    {
        perror("send");
        return EXIT_FAILURE;
    }

    // Receive response
    int n;
    if ((n = recv(sockfd, recvbuffer, sizeof(recvbuffer), 0)) < 0)
    {
        perror("recv");
        return EXIT_FAILURE;
    }

    // Check response
    if (strncmp(recvbuffer, "+OK", 3) != 0)
    {
        fprintf(stderr, "Login failed: %s\n", recvbuffer);
        return EXIT_FAILURE;
    }

    // Send list command
    char list_command[1024];
    snprintf(list_command, sizeof(list_command), "LIST \"\"\n");
    if (send(sockfd, list_command, strlen(list_command), 0) < 0)
    {
        perror("send");
        return EXIT_FAILURE;
    }

    // Receive response
    if ((n = recv(sockfd, recvbuffer, sizeof(recvbuffer), 0)) < 0)
    {
        perror("recv");
        return EXIT_FAILURE;
    }

    // Parse response
    char *mailbox_list = strstr(recvbuffer, "* LIST (\\Noselect)");
    if (mailbox_list == NULL)
    {
        fprintf(stderr, "No mailboxes found\n");
        return EXIT_FAILURE;
    }

    // Print mailbox list
    char *mailbox;
    while ((mailbox = strtok(mailbox_list, "\n")) != NULL)
    {
        printf("%s\n", mailbox);
        mailbox_list = NULL;
    }

    // Send logout command
    char logout_command[1024];
    snprintf(logout_command, sizeof(logout_command), "LOGOUT\r\n");
    if (send(sockfd, logout_command, strlen(logout_command), 0) < 0)
    {
        perror("send");
        return EXIT_FAILURE;
    }

    // Close the socket
    close(sockfd);

    return EXIT_SUCCESS;
}