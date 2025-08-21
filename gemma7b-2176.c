//Gemma-7B DATASET v1.0 Category: Network Ping Test ; Style: careful
#include <stdio.h>
#include <netdb.h>
#include <sys/socket.h>
#include <unistd.h>

int main()
{
    int sockfd, ping_status, server_port = 8080, attempts = 3;
    struct sockaddr_in server_addr;
    char ping_message[] = "Ping!";
    char received_message[1024];

    // Create a socket
    sockfd = socket(AF_INET, SOCK_STREAM, htons(6));
    if (sockfd < 0)
    {
        perror("Error creating socket");
        return 1;
    }

    // Set up the server address
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(server_port);
    server_addr.sin_addr.s_addr = inet_addr("192.168.1.1");

    // Connect to the server
    if (connect(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0)
    {
        perror("Error connecting to server");
        return 1;
    }

    // Send the ping message
    write(sockfd, ping_message, strlen(ping_message) + 1);

    // Receive the reply
    read(sockfd, received_message, 1024);

    // Check if the ping was successful
    ping_status = strcmp(received_message, "Pong!");
    if (ping_status == 0)
    {
        printf("Ping successful!\n");
    }
    else
    {
        printf("Ping failed.\n");
    }

    // Close the socket
    close(sockfd);

    return 0;
}