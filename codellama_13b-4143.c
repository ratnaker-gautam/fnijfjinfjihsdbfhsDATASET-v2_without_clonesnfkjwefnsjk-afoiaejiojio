//Code Llama-13B DATASET v1.0 Category: Building a SMTP Client ; Style: puzzling
/*
 * A simple SMTP client program that sends an email to a recipient.
 * This program uses the `socket` and `inet_aton` functions to connect to an SMTP server and send an email.
 * The program prompts the user to enter the recipient's email address and the message to be sent.
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 25 // SMTP server port
#define BUF_SIZE 1024 // buffer size for reading and writing

int main() {
    int sockfd, n;
    char buffer[BUF_SIZE];
    struct sockaddr_in server_addr;

    // create socket
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("socket");
        exit(1);
    }

    // set up server address
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(PORT);
    server_addr.sin_addr.s_addr = inet_addr("smtp.gmail.com");

    // connect to server
    if (connect(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("connect");
        exit(1);
    }

    // prompt user for recipient's email address
    printf("Enter recipient's email address: ");
    fgets(buffer, BUF_SIZE, stdin);

    // send recipient's email address to server
    n = write(sockfd, buffer, strlen(buffer));
    if (n < 0) {
        perror("write");
        exit(1);
    }

    // prompt user for message to be sent
    printf("Enter message to be sent: ");
    fgets(buffer, BUF_SIZE, stdin);

    // send message to server
    n = write(sockfd, buffer, strlen(buffer));
    if (n < 0) {
        perror("write");
        exit(1);
    }

    // close socket
    close(sockfd);

    return 0;
}