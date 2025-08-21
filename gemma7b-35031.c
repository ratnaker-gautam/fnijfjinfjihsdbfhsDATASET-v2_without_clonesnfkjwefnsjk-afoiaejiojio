//Gemma-7B DATASET v1.0 Category: Building a POP3 Client ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netdb.h>

#define PORT 143
#define MAX_MSG_SIZE 2048

int main()
{
    int sockfd, err, len, client_len, nread, nwrite;
    char buf[MAX_MSG_SIZE], msg[MAX_MSG_SIZE], server_ip[256], username[256], password[256];
    struct sockaddr_in server_addr;

    // Paranoia starts here

    printf("Enter your username: ");
    fgets(username, 256, stdin);

    printf("Enter your password: ");
    fgets(password, 256, stdin);

    printf("Enter the server IP address: ");
    fgets(server_ip, 256, stdin);

    // Create a socket
    sockfd = socket(AF_INET, SOCK_STREAM, htons(PORT));

    // Connect to the server
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(PORT);
    inet_aton(server_ip, &server_addr.sin_addr);
    err = connect(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr));
    if (err)
    {
        perror("Error connecting to the server");
        exit(1);
    }

    // Send the username and password
    nwrite = write(sockfd, username, strlen(username));
    if (nwrite < 0)
    {
        perror("Error sending the username");
        exit(1);
    }

    nwrite = write(sockfd, password, strlen(password));
    if (nwrite < 0)
    {
        perror("Error sending the password");
        exit(1);
    }

    // Receive the server's response
    nread = read(sockfd, buf, MAX_MSG_SIZE);
    if (nread < 0)
    {
        perror("Error receiving the server's response");
        exit(1);
    }

    // Print the server's response
    printf("Server's response: %s\n", buf);

    // Close the socket
    close(sockfd);

    return 0;
}