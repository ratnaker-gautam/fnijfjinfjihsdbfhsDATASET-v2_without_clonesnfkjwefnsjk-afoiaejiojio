//Falcon-180B DATASET v1.0 Category: Building a SMTP Client ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <netinet/in.h>
#include <unistd.h>
#include <errno.h>

#define BUFFER_SIZE 1024
#define SMTP_PORT 25

struct sockaddr_in server_addr;
int sockfd;
char buffer[BUFFER_SIZE];

void send_command(char *command) {
    write(sockfd, command, strlen(command));
    write(sockfd, "\r\n", 2);
}

void receive_response() {
    memset(buffer, 0, BUFFER_SIZE);
    int bytes_received = read(sockfd, buffer, BUFFER_SIZE);
    if (bytes_received <= 0) {
        printf("Error: Failed to receive response.\n");
        exit(1);
    }
    printf("Response: %s", buffer);
}

int main() {
    if ((sockfd = socket(AF_INET, SOCK_STREAM, 0)) == -1) {
        printf("Error: Failed to create socket.\n");
        exit(1);
    }

    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(SMTP_PORT);
    inet_pton(AF_INET, "smtp.example.com", &server_addr.sin_addr);

    if (connect(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1) {
        printf("Error: Failed to connect to server.\n");
        exit(1);
    }

    printf("Connected to SMTP server.\n");

    send_command("EHLO localhost");
    receive_response();

    send_command("AUTH LOGIN");
    receive_response();

    send_command("USER username");
    receive_response();

    send_command("PASS password");
    receive_response();

    send_command("MAIL FROM: sender@example.com");
    receive_response();

    send_command("RCPT TO: recipient@example.com");
    receive_response();

    send_command("DATA");
    receive_response();

    send_command("Subject: Test email\r\n");
    send_command("From: sender@example.com\r\n");
    send_command("To: recipient@example.com\r\n");
    send_command("\r\n");
    send_command("Test email body.\r\n");
    send_command(".\r\n");

    receive_response();

    close(sockfd);

    printf("Email sent successfully.\n");

    return 0;
}