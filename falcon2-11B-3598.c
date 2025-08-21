//Falcon2-11B DATASET v1.0 Category: Building a SMTP Client ; Style: artistic
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <netdb.h>

int main() {
    int sockfd, portno;
    struct sockaddr_in serv_addr;
    char buffer[1024];
    char *server = "smtp.gmail.com";
    int len = strlen(server);
    char *port = "587";
    int portlen = strlen(port);
    char *message = "Hello World!";
    int message_len = strlen(message);
    int recv_len = 0;

    // Create socket
    if ((sockfd = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
        perror("ERROR opening socket");
        exit(1);
    }

    // Connect to server
    if (connect(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
        perror("ERROR connecting");
        exit(1);
    }

    printf("Connected to SMTP server\n");

    // Send HELO command
    printf("Sending HELO command...\n");
    sprintf(buffer, "HELO %s\r\n", server);
    write(sockfd, buffer, strlen(buffer));

    // Send EHLO command
    if (strstr(server, "gmail.com")) {
        sprintf(buffer, "EHLO %s\r\n", server);
        write(sockfd, buffer, strlen(buffer));
    }

    // Send MAIL FROM command
    sprintf(buffer, "MAIL FROM:<%s>\r\n", "sender@example.com");
    write(sockfd, buffer, strlen(buffer));

    // Send RCPT TO command
    sprintf(buffer, "RCPT TO:<%s>\r\n", "receiver@example.com");
    write(sockfd, buffer, strlen(buffer));

    // Send DATA command
    sprintf(buffer, "DATA\r\n");
    write(sockfd, buffer, strlen(buffer));

    // Send message
    sprintf(buffer, "%s.\r\n", message);
    write(sockfd, buffer, strlen(buffer));

    // Send message end
    sprintf(buffer, ".\r\n");
    write(sockfd, buffer, strlen(buffer));

    // Send QUIT command
    sprintf(buffer, "QUIT\r\n");
    write(sockfd, buffer, strlen(buffer));

    // Close socket
    close(sockfd);

    return 0;
}