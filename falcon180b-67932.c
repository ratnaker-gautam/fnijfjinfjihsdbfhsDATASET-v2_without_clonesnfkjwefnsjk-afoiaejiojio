//Falcon-180B DATASET v1.0 Category: Building a POP3 Client ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <netdb.h>

#define USERNAME "your_username"
#define PASSWORD "your_password"
#define SERVER "pop.gmail.com"
#define PORT 110

int main() {
    int sockfd, n;
    struct sockaddr_in serveraddr;
    char buffer[1024];
    char username[50] = USERNAME;
    char password[50] = PASSWORD;
    char server_response[1024];
    int state;

    // create socket
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        printf("Error creating socket");
        exit(1);
    }

    // set up server address
    memset(&serveraddr, 0, sizeof(serveraddr));
    serveraddr.sin_family = AF_INET;
    serveraddr.sin_port = htons(PORT);
    serveraddr.sin_addr.s_addr = inet_addr(SERVER);

    // connect to server
    if (connect(sockfd, (struct sockaddr *)&serveraddr, sizeof(serveraddr)) < 0) {
        printf("Error connecting to server");
        exit(1);
    }

    // send username
    send(sockfd, username, strlen(username), 0);

    // get server response
    n = recv(sockfd, server_response, sizeof(server_response), 0);
    if (n < 0) {
        printf("Error receiving server response");
        exit(1);
    }
    printf("Server response: %s\n", server_response);

    // send password
    send(sockfd, password, strlen(password), 0);

    // get server response
    n = recv(sockfd, server_response, sizeof(server_response), 0);
    if (n < 0) {
        printf("Error receiving server response");
        exit(1);
    }
    printf("Server response: %s\n", server_response);

    // send command to list messages
    char command[50] = "LIST";
    send(sockfd, command, strlen(command), 0);

    // get server response
    n = recv(sockfd, server_response, sizeof(server_response), 0);
    if (n < 0) {
        printf("Error receiving server response");
        exit(1);
    }
    printf("Server response: %s\n", server_response);

    // get message headers
    char headers[1024];
    n = recv(sockfd, headers, sizeof(headers), 0);
    if (n < 0) {
        printf("Error receiving message headers");
        exit(1);
    }
    printf("Message headers: %s\n", headers);

    // get message body
    char body[1024];
    n = recv(sockfd, body, sizeof(body), 0);
    if (n < 0) {
        printf("Error receiving message body");
        exit(1);
    }
    printf("Message body: %s\n", body);

    // close socket
    close(sockfd);
    return 0;
}