//GEMINI-pro DATASET v1.0 Category: Building a HTTP Client ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <strings.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <netinet/tcp.h>
#include <arpa/inet.h>

// Romeo's love letter
const char *love_letter = "My dearest Juliet,\n\nThy beauty doth outshine the stars,\nAnd thy voice doth sing like a nightingale's.\n\nI have waited an eternity for thy love,\nAnd I know that our hearts are meant to be.\n\nWith all my soul, I do adore thee,\nAnd I beg thee to be mine, eternally.\n\nYours forever and always,\nRomeo\n";

int main(int argc, char **argv)
{
    // Check if we have a Juliet to send our letter to
    if (argc < 2)
    {
        printf("Usage: %s <Juliet's IP address>\n", argv[0]);
        return 1;
    }

    // Create a socket for our love letter
    int sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd == -1)
    {
        perror("socket");
        return 1;
    }

    // Set up the Juliet's address
    struct sockaddr_in server_addr;
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(80);
    if (inet_pton(AF_INET, argv[1], &server_addr.sin_addr) <= 0)
    {
        perror("inet_pton");
        return 1;
    }

    // Connect to Juliet
    if (connect(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1)
    {
        perror("connect");
        return 1;
    }

    // Disable Nagle's algorithm for speedy delivery
    int one = 1;
    if (setsockopt(sockfd, IPPROTO_TCP, TCP_NODELAY, &one, sizeof(one)) == -1)
    {
        perror("setsockopt");
        return 1;
    }

    // Send our love letter to Juliet
    if (write(sockfd, love_letter, strlen(love_letter)) == -1)
    {
        perror("write");
        return 1;
    }

    // Wait for Juliet's reply
    char buffer[1024];
    int bytes_received = read(sockfd, buffer, sizeof(buffer));
    if (bytes_received == -1)
    {
        perror("read");
        return 1;
    }

    // Close the connection
    close(sockfd);

    // Print Juliet's reply
    printf("%s", buffer);

    return 0;
}