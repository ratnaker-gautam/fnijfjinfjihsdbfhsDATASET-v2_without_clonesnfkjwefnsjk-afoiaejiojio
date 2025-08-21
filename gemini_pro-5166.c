//GEMINI-pro DATASET v1.0 Category: Building a POP3 Client ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define POP3_PORT 110

int main(int argc, char *argv[])
{
    int sockfd;
    struct sockaddr_in servaddr;
    char recvline[1024];

    if (argc != 3)
    {
        fprintf(stderr, "Usage: %s <hostname> <username>\n", argv[0]);
        exit(EXIT_FAILURE);
    }

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0)
    {
        perror("socket");
        exit(EXIT_FAILURE);
    }

    memset(&servaddr, 0, sizeof(servaddr));
    servaddr.sin_family = AF_INET;
    servaddr.sin_port = htons(POP3_PORT);

    if (inet_pton(AF_INET, argv[1], &servaddr.sin_addr) <= 0)
    {
        perror("inet_pton");
        exit(EXIT_FAILURE);
    }

    if (connect(sockfd, (struct sockaddr *)&servaddr, sizeof(servaddr)) < 0)
    {
        perror("connect");
        exit(EXIT_FAILURE);
    }

    // Receive the greeting message from the server
    memset(recvline, 0, sizeof(recvline));
    if (read(sockfd, recvline, sizeof(recvline)) < 0)
    {
        perror("read");
        exit(EXIT_FAILURE);
    }

    // Send the USER command along with the username
    memset(recvline, 0, sizeof(recvline));
    sprintf(recvline, "USER %s\r\n", argv[2]);
    if (write(sockfd, recvline, strlen(recvline)) < 0)
    {
        perror("write");
        exit(EXIT_FAILURE);
    }

    // Receive the response from the server to the USER command
    memset(recvline, 0, sizeof(recvline));
    if (read(sockfd, recvline, sizeof(recvline)) < 0)
    {
        perror("read");
        exit(EXIT_FAILURE);
    }

    // Check if the username is accepted
    if (strncmp(recvline, "+OK", 3) != 0)
    {
        fprintf(stderr, "Error: Username not accepted\n");
        exit(EXIT_FAILURE);
    }

    // Send the PASS command along with the password
    memset(recvline, 0, sizeof(recvline));
    sprintf(recvline, "PASS %s\r\n", argv[3]);
    if (write(sockfd, recvline, strlen(recvline)) < 0)
    {
        perror("write");
        exit(EXIT_FAILURE);
    }

    // Receive the response from the server to the PASS command
    memset(recvline, 0, sizeof(recvline));
    if (read(sockfd, recvline, sizeof(recvline)) < 0)
    {
        perror("read");
        exit(EXIT_FAILURE);
    }

    // Check if the password is accepted
    if (strncmp(recvline, "+OK", 3) != 0)
    {
        fprintf(stderr, "Error: Password not accepted\n");
        exit(EXIT_FAILURE);
    }

    // Send the STAT command to get the mailbox status
    memset(recvline, 0, sizeof(recvline));
    sprintf(recvline, "STAT\r\n");
    if (write(sockfd, recvline, strlen(recvline)) < 0)
    {
        perror("write");
        exit(EXIT_FAILURE);
    }

    // Receive the response from the server to the STAT command
    memset(recvline, 0, sizeof(recvline));
    if (read(sockfd, recvline, sizeof(recvline)) < 0)
    {
        perror("read");
        exit(EXIT_FAILURE);
    }

    // Parse the mailbox status information
    int num_messages, total_size;
    sscanf(recvline, "+OK %d %d", &num_messages, &total_size);

    printf("Mailbox status:\n");
    printf("  Number of messages: %d\n", num_messages);
    printf("  Total size of messages: %d bytes\n", total_size);

    // Send the LIST command to get the list of messages
    memset(recvline, 0, sizeof(recvline));
    sprintf(recvline, "LIST\r\n");
    if (write(sockfd, recvline, strlen(recvline)) < 0)
    {
        perror("write");
        exit(EXIT_FAILURE);
    }

    // Receive the response from the server to the LIST command
    memset(recvline, 0, sizeof(recvline));
    if (read(sockfd, recvline, sizeof(recvline)) < 0)
    {
        perror("read");
        exit(EXIT_FAILURE);
    }

    // Parse the list of messages
    int message_num, message_size;
    while (sscanf(recvline, "%d %d\r\n", &message_num, &message_size) == 2)
    {
        printf("Message %d: %d bytes\n", message_num, message_size);
        memset(recvline, 0, sizeof(recvline));
        if (read(sockfd, recvline, sizeof(recvline)) < 0)
        {
            perror("read");
            exit(EXIT_FAILURE);
        }
    }

    // Send the QUIT command to terminate the connection
    memset(recvline, 0, sizeof(recvline));
    sprintf(recvline, "QUIT\r\n");
    if (write(sockfd, recvline, strlen(recvline)) < 0)
    {
        perror("write");
        exit(EXIT_FAILURE);
    }

    // Receive the response from the server to the QUIT command
    memset(recvline, 0, sizeof(recvline));
    if (read(sockfd, recvline, sizeof(recvline)) < 0)
    {
        perror("read");
        exit(EXIT_FAILURE);
    }

    // Check if the connection was terminated successfully
    if (strncmp(recvline, "+OK", 3) != 0)
    {
        fprintf(stderr, "Error: Connection not terminated successfully\n");
        exit(EXIT_FAILURE);
    }

    close(sockfd);

    return 0;
}