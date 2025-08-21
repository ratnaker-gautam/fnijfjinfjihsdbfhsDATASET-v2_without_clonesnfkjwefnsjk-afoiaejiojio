//Falcon2-11B DATASET v1.0 Category: Building a SMTP Client ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <netdb.h>
#include <netinet/in.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <time.h>

#define PORT 25

int main()
{
    // Create a socket
    int sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("socket creation failed");
        exit(EXIT_FAILURE);
    }

    // Create a new host struct
    struct sockaddr_in server_addr;
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(PORT);

    // Create a char array for the hostname
    char hostname[NI_MAXHOST];

    // Resolve the hostname to an IP address
    gethostname(hostname, NI_MAXHOST);

    // Convert the hostname to an IP address
    if (getnameinfo((struct sockaddr*)&server_addr, sizeof(server_addr), hostname, NI_MAXHOST, NULL, 0, NI_NUMERICHOST)!= 0) {
        perror("getnameinfo failed");
        exit(EXIT_FAILURE);
    }

    // Connect to the server
    if (connect(sockfd, (struct sockaddr*)&server_addr, sizeof(server_addr)) < 0) {
        perror("connect failed");
        exit(EXIT_FAILURE);
    }

    // Send the email
    char email[256];
    strcpy(email, "From: sender@example.com\r\nTo: recipient@example.com\r\nSubject: Test Email\r\n\r\nHello, this is a test email.");
    send(sockfd, email, strlen(email), 0);

    // Close the socket
    close(sockfd);

    return 0;
}