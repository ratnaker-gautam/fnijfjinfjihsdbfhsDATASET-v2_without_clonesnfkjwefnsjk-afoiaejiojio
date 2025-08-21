//Gemma-7B DATASET v1.0 Category: Building a SMTP Client ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <netdb.h>
#include <unistd.h>

#define MAX_MSG_SIZE 1024

int main()
{
    int sockfd;
    struct sockaddr_in server_addr;
    char msg_buffer[MAX_MSG_SIZE];
    char send_buf[MAX_MSG_SIZE];
    char recv_buf[MAX_MSG_SIZE];
    int port = 25;
    int server_len = sizeof(server_addr);
    int num_bytes;

    // Connect to the SMTP server
    sockfd = socket(AF_INET, SOCK_STREAM, htons(port));
    if (sockfd < 0)
    {
        perror("Error connecting to server");
        exit(1);
    }

    // Set up the server address
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(port);
    server_addr.sin_addr.s_addr = inet_addr("localhost");

    // Connect to the server
    if (connect(sockfd, (struct sockaddr *)&server_addr, server_len) < 0)
    {
        perror("Error connecting to server");
        exit(1);
    }

    // Send a message
    printf("Enter your message: ");
    fgets(send_buf, MAX_MSG_SIZE, stdin);

    // Send the message
    num_bytes = send(sockfd, send_buf, strlen(send_buf) + 1, 0);
    if (num_bytes < 0)
    {
        perror("Error sending message");
        exit(1);
    }

    // Receive a message
    num_bytes = recv(sockfd, recv_buf, MAX_MSG_SIZE, 0);
    if (num_bytes < 0)
    {
        perror("Error receiving message");
        exit(1);
    }

    // Print the received message
    printf("Received message: %s", recv_buf);

    // Close the socket
    close(sockfd);

    return 0;
}