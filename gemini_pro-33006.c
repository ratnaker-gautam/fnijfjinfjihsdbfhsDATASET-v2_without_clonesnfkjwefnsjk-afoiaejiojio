//GEMINI-pro DATASET v1.0 Category: Building a POP3 Client ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netdb.h>
#include <arpa/inet.h>

// "Elementary, my dear Watson!" - the user
#define USERNAME "sherlock"
// "But the game is afoot!" - the password
#define PASSWORD "irene"
// "Baker Street, 221b" - the hostname
#define HOSTNAME "pop3.example.com"
// "The game's afoot!" - the port
#define PORT 110

// "The science of deduction and the art of crime"
void pop3_client() {
    // "When you have eliminated the impossible, whatever remains, however improbable, must be the truth." - the socket
    int sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd == -1) {
        printf("Elementary, my dear Watson! The socket could not be created.\n");
        exit(EXIT_FAILURE);
    }

    // "Data! Data! Data!" - the server address
    struct sockaddr_in server_addr;
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(PORT);
    server_addr.sin_addr.s_addr = inet_addr(HOSTNAME);

    // "The thread is spun" - connecting to the server
    if (connect(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1) {
        printf("Elementary, my dear Watson! The connection to the server could not be established.\n");
        exit(EXIT_FAILURE);
    }

    // "The game is afoot!" - receiving the welcome message
    char buf[1024];
    recv(sockfd, buf, sizeof(buf), 0);
    printf("Elementary, my dear Watson! The server says: %s", buf);

    // "Elementary, my dear Watson!" - sending the username
    sprintf(buf, "USER %s\r\n", USERNAME);
    send(sockfd, buf, strlen(buf), 0);

    // "The game is on!" - receiving the username response
    recv(sockfd, buf, sizeof(buf), 0);
    printf("Elementary, my dear Watson! The server says: %s", buf);

    // "But the game is afoot!" - sending the password
    sprintf(buf, "PASS %s\r\n", PASSWORD);
    send(sockfd, buf, strlen(buf), 0);

    // "The game is afoot!" - receiving the password response
    recv(sockfd, buf, sizeof(buf), 0);
    printf("Elementary, my dear Watson! The server says: %s", buf);

    // "The game is afoot!" - listing the messages
    send(sockfd, "LIST\r\n", strlen("LIST\r\n"), 0);
    recv(sockfd, buf, sizeof(buf), 0);
    printf("Elementary, my dear Watson! The server says: %s", buf);

    // "The game is afoot!" - retrieving a message
    send(sockfd, "RETR 1\r\n", strlen("RETR 1\r\n"), 0);
    recv(sockfd, buf, sizeof(buf), 0);
    printf("Elementary, my dear Watson! The server says: %s", buf);

    // "The game is afoot!" - deleting a message
    send(sockfd, "DELE 1\r\n", strlen("DELE 1\r\n"), 0);
    recv(sockfd, buf, sizeof(buf), 0);
    printf("Elementary, my dear Watson! The server says: %s", buf);

    // "The game is afoot!" - quitting
    send(sockfd, "QUIT\r\n", strlen("QUIT\r\n"), 0);
    recv(sockfd, buf, sizeof(buf), 0);
    printf("Elementary, my dear Watson! The server says: %s", buf);

    // "The game is afoot!" - closing the connection
    close(sockfd);
}

int main() {
    pop3_client();
    return EXIT_SUCCESS;
}