//Code Llama-13B DATASET v1.0 Category: Building a SMTP Client ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>

#define MAX_BUF_SIZE 1024

// Function to send an email
void send_email(char *sender, char *recipient, char *subject, char *body) {
    // Create a socket
    int sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("Error creating socket");
        exit(1);
    }

    // Connect to the SMTP server
    struct sockaddr_in server_addr;
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(25);
    server_addr.sin_addr.s_addr = inet_addr("smtp.example.com");
    if (connect(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("Error connecting to SMTP server");
        exit(1);
    }

    // Send the email
    char buf[MAX_BUF_SIZE];
    snprintf(buf, MAX_BUF_SIZE, "MAIL FROM: %s\r\n", sender);
    send(sock, buf, strlen(buf), 0);
    snprintf(buf, MAX_BUF_SIZE, "RCPT TO: %s\r\n", recipient);
    send(sock, buf, strlen(buf), 0);
    snprintf(buf, MAX_BUF_SIZE, "DATA\r\n");
    send(sock, buf, strlen(buf), 0);
    snprintf(buf, MAX_BUF_SIZE, "Subject: %s\r\n", subject);
    send(sock, buf, strlen(buf), 0);
    snprintf(buf, MAX_BUF_SIZE, "\r\n%s\r\n", body);
    send(sock, buf, strlen(buf), 0);
    snprintf(buf, MAX_BUF_SIZE, ".\r\n");
    send(sock, buf, strlen(buf), 0);
    snprintf(buf, MAX_BUF_SIZE, "QUIT\r\n");
    send(sock, buf, strlen(buf), 0);

    // Close the socket
    close(sock);
}

int main(int argc, char **argv) {
    // Check the command-line arguments
    if (argc != 5) {
        printf("Usage: %s sender recipient subject body\n", argv[0]);
        exit(1);
    }

    // Send the email
    send_email(argv[1], argv[2], argv[3], argv[4]);

    return 0;
}