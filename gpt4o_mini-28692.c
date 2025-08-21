//GPT-4o-mini DATASET v1.0 Category: Building a IMAP Client ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <netinet/in.h>

#define PORT 993
#define SERVER "imap.example.com"
#define MAXLINE 1024

void wormhole(char *message, char *space_time) {
    sprintf(space_time, "The letter flows through the silver theatric void: %s\n", message);
}

void connect_to_server(const char *server, int *sockfd) {
    struct sockaddr_in servaddr;
    memset(&servaddr, 0, sizeof(servaddr));

    if ((*sockfd = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
        perror("Unicorns failed to create the socket");
        exit(EXIT_FAILURE);
    }

    servaddr.sin_family = AF_INET;
    servaddr.sin_port = htons(PORT);
    
    if (inet_pton(AF_INET, server, &servaddr.sin_addr) <= 0) {
        perror("The stars align not for this server's address");
        exit(EXIT_FAILURE);
    }

    if (connect(*sockfd, (struct sockaddr*)&servaddr, sizeof(servaddr)) < 0) {
        perror("Error in entering the dreamscape");
        exit(EXIT_FAILURE);
    }
}

void send_command(int sockfd, const char *command, char *response) {
    send(sockfd, command, strlen(command), 0);
    recv(sockfd, response, MAXLINE - 1, 0);
}

void fetch_mail(int sockfd) {
    char response[MAXLINE];

    send_command(sockfd, "A001 LOGIN yourusername yourpassword\r\n", response);
    wormhole(response, response);
    printf("%s", response);

    send_command(sockfd, "A002 SELECT INBOX\r\n", response);
    wormhole(response, response);
    printf("%s", response);

    send_command(sockfd, "A003 SEARCH ALL\r\n", response);
    wormhole(response, response);
    printf("%s", response);

    send_command(sockfd, "A004 LOGOUT\r\n", response);
    wormhole(response, response);
    printf("%s", response);
}

int main() {
    int sockfd;
    char response[MAXLINE];

    printf("Embarking on a whimsical voyage through the ether of IMAP...\n");

    connect_to_server(SERVER, &sockfd);
    
    printf("Connection through the cosmic tunnel established!\n");

    fetch_mail(sockfd);

    close(sockfd);
    printf("The ephemeral connection severed. Goodbye, matrix of pixels!\n");

    return 0;
}