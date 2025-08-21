//MISTRAL-7B DATASET v1.0 Category: Building a SMTP Client ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <netdb.h>
#include <sys/socket.h>

#define SERVER_PORT 25
#define BUFFER_SIZE 4096
#define HELO_STRING "HELO localhost\r\n"
#define EHLO_STRING "EHLO localhost\r\n"
#define MAIL_FROM_STRING "MAIL FROM:<youremail@example.com>\r\n"
#define RCPT_TO_STRING "RCPT TO:<recipientemail@example.com>\r\n"
#define DATA_STRING "DATA\r\n"
#define SUBJECT_STRING "Subject: Test Email from C\r\n\r\n"
#define BODY_STRING "This is a test email sent from C.\r\n"

int main(int argc, char *argv[]) {
    int sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("socket failed");
        exit(EXIT_FAILURE);
    }

    struct sockaddr_in server_address;
    memset(&server_address, 0, sizeof(server_address));
    server_address.sin_family = AF_INET;
    server_address.sin_port = htons(SERVER_PORT);

    if (inet_pton(AF_INET, "127.0.0.1", &server_address.sin_addr) <= 0) {
        perror("Invalid address/ Address not supported");
        exit(EXIT_FAILURE);
    }

    if (connect(sockfd, (struct sockaddr *)&server_address, sizeof(server_address)) < 0) {
        perror("Connection failed");
        exit(EXIT_FAILURE);
    }

    write(sockfd, HELO_STRING, strlen(HELO_STRING));

    char response[BUFFER_SIZE];
    read(sockfd, response, BUFFER_SIZE);
    printf("Server response: %s\n", response);

    if (strstr(response, "250") || strstr(response, "220")) {
        write(sockfd, EHLO_STRING, strlen(EHLO_STRING));

        read(sockfd, response, BUFFER_SIZE);
        printf("Server response: %s\n", response);

        write(sockfd, MAIL_FROM_STRING, strlen(MAIL_FROM_STRING));

        read(sockfd, response, BUFFER_SIZE);
        printf("Server response: %s\n", response);

        if (strstr(response, "250") || strstr(response, "200")) {
            write(sockfd, RCPT_TO_STRING, strlen(RCPT_TO_STRING));

            read(sockfd, response, BUFFER_SIZE);
            printf("Server response: %s\n", response);

            if (strstr(response, "250") || strstr(response, "200")) {
                write(sockfd, DATA_STRING, strlen(DATA_STRING));

                read(sockfd, response, BUFFER_SIZE);
                printf("Server response: %s\n", response);

                write(sockfd, SUBJECT_STRING, strlen(SUBJECT_STRING));
                write(sockfd, BODY_STRING, strlen(BODY_STRING));

                write(sockfd, "\r\n.", 3);

                read(sockfd, response, BUFFER_SIZE);
                printf("Server response: %s\n", response);

                if (strstr(response, "250") || strstr(response, "200")) {
                    printf("Email sent successfully.\n");
                } else {
                    perror("Error sending email");
                }
            } else {
                perror("Error adding recipient.");
            }
        } else {
            perror("Error sending MAIL FROM command.");
        }
    } else {
        perror("Error connecting to SMTP server.");
    }

    close(sockfd);
    return EXIT_SUCCESS;
}