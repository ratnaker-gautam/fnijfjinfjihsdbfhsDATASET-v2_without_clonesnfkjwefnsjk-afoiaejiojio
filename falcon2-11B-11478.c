//Falcon2-11B DATASET v1.0 Category: Building a POP3 Client ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define SERVER_PORT 110
#define SERVER_ADDR "localhost"

int main(int argc, char *argv[]) {
    // Create a socket
    int sockfd;
    if ((sockfd = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
        perror("socket failed");
        exit(EXIT_FAILURE);
    }

    // Prepare the address structure
    struct sockaddr_in server_addr;
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(SERVER_PORT);
    server_addr.sin_addr.s_addr = inet_addr(SERVER_ADDR);

    // Connect to the server
    if (connect(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("connect failed");
        exit(EXIT_FAILURE);
    }

    // Send the username
    char username[] = "testuser";
    int username_len = strlen(username);
    if (send(sockfd, username, username_len, 0) < 0) {
        perror("send failed");
        exit(EXIT_FAILURE);
    }

    // Send the password
    char password[] = "testpassword";
    int password_len = strlen(password);
    if (send(sockfd, password, password_len, 0) < 0) {
        perror("send failed");
        exit(EXIT_FAILURE);
    }

    // Receive the response
    char response[1024];
    if (recv(sockfd, response, sizeof(response), 0) < 0) {
        perror("recv failed");
        exit(EXIT_FAILURE);
    }

    // Print the response
    printf("Response: %s\n", response);

    // Close the socket
    close(sockfd);

    return 0;
}