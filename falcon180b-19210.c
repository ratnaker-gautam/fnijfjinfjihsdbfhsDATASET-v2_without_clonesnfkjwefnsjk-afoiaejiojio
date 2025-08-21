//Falcon-180B DATASET v1.0 Category: Building a SMTP Client ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define BUFFER_SIZE 1024

// Function to send an email
int send_email(int sockfd, char *to, char *subject, char *body) {
    char command[BUFFER_SIZE];
    sprintf(command, "MAIL FROM:<sender@example.com>\r\n");
    send(sockfd, command, strlen(command), 0);

    char response[BUFFER_SIZE];
    int bytes_received = recv(sockfd, response, BUFFER_SIZE, 0);
    if (bytes_received <= 0) {
        printf("Error receiving response to MAIL FROM command\n");
        return 1;
    }

    sprintf(command, "RCPT TO:<%s>\r\n", to);
    send(sockfd, command, strlen(command), 0);

    bytes_received = recv(sockfd, response, BUFFER_SIZE, 0);
    if (bytes_received <= 0) {
        printf("Error receiving response to RCPT TO command\n");
        return 1;
    }

    sprintf(command, "DATA\r\n");
    send(sockfd, command, strlen(command), 0);

    sprintf(command, "Subject: %s\r\n", subject);
    send(sockfd, command, strlen(command), 0);

    sprintf(command, "\r\n%s", body);
    send(sockfd, command, strlen(command), 0);

    sprintf(command, ".\r\n");
    send(sockfd, command, strlen(command), 0);

    bytes_received = recv(sockfd, response, BUFFER_SIZE, 0);
    if (bytes_received <= 0) {
        printf("Error receiving response to DATA command\n");
        return 1;
    }

    printf("Email sent successfully!\n");
    return 0;
}

// Function to connect to the SMTP server
int connect_to_server(char *hostname, int port) {
    int sockfd;
    struct sockaddr_in server_addr;

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd == -1) {
        printf("Error creating socket\n");
        return 1;
    }

    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(port);
    inet_pton(AF_INET, hostname, &server_addr.sin_addr);

    if (connect(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1) {
        printf("Error connecting to server\n");
        return 1;
    }

    return sockfd;
}

int main() {
    char to[100] = "recipient@example.com";
    char subject[100] = "Test email";
    char body[1000] = "Hello, this is a test email sent from a C program using SMTP.\n";

    int sockfd = connect_to_server("smtp.example.com", 25);
    if (sockfd == -1) {
        return 1;
    }

    send_email(sockfd, to, subject, body);

    close(sockfd);
    return 0;
}