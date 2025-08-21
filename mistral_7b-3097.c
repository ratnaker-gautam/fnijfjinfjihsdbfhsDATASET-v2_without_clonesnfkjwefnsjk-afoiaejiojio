//MISTRAL-7B DATASET v1.0 Category: Building a SMTP Client ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <netdb.h>
#include <sys/socket.h>

#define SERVER_PORT 25
#define BUFFER_SIZE 4096
#define HELO_STRING "E:mailSender v1.0 (http://example.com)\r\n"
#define MAIL_FROM "sender@example.com\r\n"
#define RCPT_TO "recipient@example.com\r\n"
#define DATA_STRING "250 OK ID:12345\r\n"
#define DATA_START "354 Start mail input; end with <CRLF>.<CRLF>\r\n"
#define DATA_END "\r\n.\r\n"
#define QUIT_STRING "QUIT\r\n"

int main() {
    int sockfd, portno, n;
    struct sockaddr_in serv_addr;
    struct hostent *server;

    char buffer[BUFFER_SIZE];
    char helo[sizeof(HELO_STRING)];
    char mail[sizeof(MAIL_FROM)];
    char rcpt[sizeof(RCPT_TO)];
    char data[sizeof(DATA_START)];
    char subject[50];
    char body[200];

    strcpy(subject, "Test Email from C");
    strcpy(body, "This is a test email sent from C.");

    // Initialize socket
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("ERROR opening socket");
        exit(1);
    }

    // Prepare server address
    portno = SERVER_PORT;
    server = gethostbyname("smtp.gmail.com");
    bzero((char *) &serv_addr, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    bcopy((char *)server->h_addr,
         (char *)&serv_addr.sin_addr.s_addr,
         server->h_length);
    serv_addr.sin_port = htons(portno);

    // Connect to the server
    if (connect(sockfd, (struct sockaddr *) &serv_addr, sizeof(serv_addr)) < 0) {
        perror("ERROR connecting");
        exit(1);
    }

    // Send HELO command
    snprintf(helo, sizeof(HELO_STRING), HELO_STRING);
    send(sockfd, helo, strlen(helo), 0);

    // Send MAIL FROM command
    snprintf(mail, sizeof(MAIL_FROM), MAIL_FROM);
    send(sockfd, mail, strlen(mail), 0);

    // Send RCPT TO command
    snprintf(rcpt, sizeof(RCPT_TO), RCPT_TO);
    send(sockfd, rcpt, strlen(rcpt), 0);

    // Wait for 250 OK response
    n = recv(sockfd, buffer, BUFFER_SIZE, 0);
    if (strstr(buffer, DATA_STRING) != NULL) {
        // Send DATA command
        send(sockfd, "DATA\r\n", 5, 0);

        // Send email data
        send(sockfd, subject, strlen(subject), 0);
        send(sockfd, ": ", 1, 0);
        send(sockfd, body, strlen(body), 0);

        // Send DATA end command
        send(sockfd, DATA_END, strlen(DATA_END), 0);

        // Wait for 250 OK response
        n = recv(sockfd, buffer, BUFFER_SIZE, 0);
        if (strstr(buffer, DATA_STRING) == NULL) {
            fprintf(stderr, "Error: Failed to send email data\n");
            exit(1);
        }

        // Send QUIT command
        send(sockfd, QUIT_STRING, strlen(QUIT_STRING), 0);

        // Close socket
        close(sockfd);
        printf("Email sent successfully!\n");
    } else {
        fprintf(stderr, "Error: Failed to authenticate\n");
        exit(1);
    }

    return 0;
}