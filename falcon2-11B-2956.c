//Falcon2-11B DATASET v1.0 Category: Email Client ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <netdb.h>
#include <arpa/inet.h>

#define PORT 25

int main(int argc, char *argv[])
{
    int sockfd, n;
    struct sockaddr_in serv_addr;
    char recv_buf[1024];
    char send_buf[1024];
    char email_address[100];
    char message[1000];

    // set up the server address structure
    memset((char *) &serv_addr, '0', sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_port = htons(PORT);
    serv_addr.sin_addr.s_addr = inet_addr("localhost");

    // create a socket
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0)
    {
        perror("ERROR opening socket");
        exit(1);
    }

    // connect to the server
    if (connect(sockfd, (struct sockaddr *) &serv_addr, sizeof(serv_addr)) < 0)
    {
        perror("ERROR connecting");
        exit(1);
    }

    // prompt user for email address
    printf("Enter email address: ");
    fgets(email_address, sizeof(email_address), stdin);

    // prompt user for message
    printf("Enter message: ");
    fgets(message, sizeof(message), stdin);

    // send email address
    strcpy(send_buf, "MAIL FROM: ");
    strcat(send_buf, email_address);
    strcat(send_buf, "\r\n");
    send(sockfd, send_buf, strlen(send_buf), 0);

    // send message
    strcpy(send_buf, "RCPT TO: ");
    strcat(send_buf, email_address);
    strcat(send_buf, "\r\n");
    send(sockfd, send_buf, strlen(send_buf), 0);

    // send message
    strcpy(send_buf, "DATA\r\n");
    send(sockfd, send_buf, strlen(send_buf), 0);

    // send message
    strcpy(send_buf, "From: ");
    strcat(send_buf, email_address);
    strcat(send_buf, "\r\n");
    send(sockfd, send_buf, strlen(send_buf), 0);

    // send message
    strcpy(send_buf, "To: ");
    strcat(send_buf, email_address);
    strcat(send_buf, "\r\n");
    send(sockfd, send_buf, strlen(send_buf), 0);

    // send message
    strcpy(send_buf, "Subject: ");
    strcat(send_buf, "Test Subject");
    strcat(send_buf, "\r\n");
    send(sockfd, send_buf, strlen(send_buf), 0);

    // send message
    strcpy(send_buf, "Content-Type: text/plain; charset=utf-8\r\n\r\n");
    strcat(send_buf, message);
    strcat(send_buf, "\r\n.\r\n");
    send(sockfd, send_buf, strlen(send_buf), 0);

    // receive the reply
    strcpy(recv_buf, "OK");
    recv(sockfd, recv_buf, sizeof(recv_buf), 0);

    // close the socket
    close(sockfd);

    return 0;
}