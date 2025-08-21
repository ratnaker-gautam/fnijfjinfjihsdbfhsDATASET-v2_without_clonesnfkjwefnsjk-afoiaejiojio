//Falcon-180B DATASET v1.0 Category: Building a POP3 Client ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <errno.h>

#define BUFFER_SIZE 1024
#define POP3_PORT 110
#define USERNAME "your_username"
#define PASSWORD "your_password"

int main()
{
    int sockfd;
    struct sockaddr_in server_addr;
    char buffer[BUFFER_SIZE];
    char username[50] = USERNAME;
    char password[50] = PASSWORD;
    char response[BUFFER_SIZE];
    int n;

    // Create socket
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd == -1)
    {
        printf("Error: Can't create socket\n");
        exit(1);
    }

    // Connect to server
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(POP3_PORT);
    inet_pton(AF_INET, "pop.gmail.com", &server_addr.sin_addr);

    if (connect(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1)
    {
        printf("Error: Can't connect to server\n");
        exit(1);
    }

    // Send USER command
    sprintf(buffer, "USER %s\r\n", username);
    write(sockfd, buffer, strlen(buffer));
    bzero(buffer, BUFFER_SIZE);
    n = read(sockfd, buffer, BUFFER_SIZE);
    if (n <= 0)
    {
        printf("Error: Can't read response\n");
        exit(1);
    }
    printf("Server response: %s", buffer);

    // Send PASS command
    sprintf(buffer, "PASS %s\r\n", password);
    write(sockfd, buffer, strlen(buffer));
    bzero(buffer, BUFFER_SIZE);
    n = read(sockfd, buffer, BUFFER_SIZE);
    if (n <= 0)
    {
        printf("Error: Can't read response\n");
        exit(1);
    }
    printf("Server response: %s", buffer);

    // Send STAT command
    sprintf(buffer, "STAT\r\n");
    write(sockfd, buffer, strlen(buffer));
    bzero(buffer, BUFFER_SIZE);
    n = read(sockfd, buffer, BUFFER_SIZE);
    if (n <= 0)
    {
        printf("Error: Can't read response\n");
        exit(1);
    }
    printf("Server response: %s", buffer);

    // Close socket
    close(sockfd);

    return 0;
}