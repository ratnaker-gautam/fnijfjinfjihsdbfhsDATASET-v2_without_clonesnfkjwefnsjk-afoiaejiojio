//GEMINI-pro DATASET v1.0 Category: Building a SMTP Client ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

// Function to send an email
int send_email(char *smtp_server, int port, char *sender, char *recipient, char *subject, char *body) {
    // Create a socket
    int sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("socket");
        return -1;
    }

    // Connect to the SMTP server
    struct sockaddr_in server_addr;
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(port);
    server_addr.sin_addr.s_addr = inet_addr(smtp_server);
    if (connect(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("connect");
        close(sock);
        return -1;
    }

    // Receive the welcome message from the SMTP server
    char buffer[1024];
    memset(buffer, 0, sizeof(buffer));
    if (recv(sock, buffer, sizeof(buffer), 0) < 0) {
        perror("recv");
        close(sock);
        return -1;
    }

    // Send the HELO command
    sprintf(buffer, "HELO %s\r\n", smtp_server);
    if (send(sock, buffer, strlen(buffer), 0) < 0) {
        perror("send");
        close(sock);
        return -1;
    }

    // Receive the response from the SMTP server
    memset(buffer, 0, sizeof(buffer));
    if (recv(sock, buffer, sizeof(buffer), 0) < 0) {
        perror("recv");
        close(sock);
        return -1;
    }

    // Send the MAIL FROM command
    sprintf(buffer, "MAIL FROM: <%s>\r\n", sender);
    if (send(sock, buffer, strlen(buffer), 0) < 0) {
        perror("send");
        close(sock);
        return -1;
    }

    // Receive the response from the SMTP server
    memset(buffer, 0, sizeof(buffer));
    if (recv(sock, buffer, sizeof(buffer), 0) < 0) {
        perror("recv");
        close(sock);
        return -1;
    }

    // Send the RCPT TO command
    sprintf(buffer, "RCPT TO: <%s>\r\n", recipient);
    if (send(sock, buffer, strlen(buffer), 0) < 0) {
        perror("send");
        close(sock);
        return -1;
    }

    // Receive the response from the SMTP server
    memset(buffer, 0, sizeof(buffer));
    if (recv(sock, buffer, sizeof(buffer), 0) < 0) {
        perror("recv");
        close(sock);
        return -1;
    }

    // Send the DATA command
    sprintf(buffer, "DATA\r\n");
    if (send(sock, buffer, strlen(buffer), 0) < 0) {
        perror("send");
        close(sock);
        return -1;
    }

    // Receive the response from the SMTP server
    memset(buffer, 0, sizeof(buffer));
    if (recv(sock, buffer, sizeof(buffer), 0) < 0) {
        perror("recv");
        close(sock);
        return -1;
    }

    // Send the email body
    sprintf(buffer, "From: %s\r\n", sender);
    if (send(sock, buffer, strlen(buffer), 0) < 0) {
        perror("send");
        close(sock);
        return -1;
    }

    sprintf(buffer, "To: %s\r\n", recipient);
    if (send(sock, buffer, strlen(buffer), 0) < 0) {
        perror("send");
        close(sock);
        return -1;
    }

    sprintf(buffer, "Subject: %s\r\n", subject);
    if (send(sock, buffer, strlen(buffer), 0) < 0) {
        perror("send");
        close(sock);
        return -1;
    }

    sprintf(buffer, "\r\n%s\r\n", body);
    if (send(sock, buffer, strlen(buffer), 0) < 0) {
        perror("send");
        close(sock);
        return -1;
    }

    // Send the QUIT command
    sprintf(buffer, "QUIT\r\n");
    if (send(sock, buffer, strlen(buffer), 0) < 0) {
        perror("send");
        close(sock);
        return -1;
    }

    // Close the socket
    close(sock);

    return 0;
}

// Main function
int main() {
    // Set the SMTP server, port, sender, recipient, subject, and body
    char *smtp_server = "smtp.gmail.com";
    int port = 587;
    char *sender = "your_email_address";
    char *recipient = "recipient_email_address";
    char *subject = "Hello from the SMTP client";
    char *body = "This is an email sent from the SMTP client.";

    // Send the email
    if (send_email(smtp_server, port, sender, recipient, subject, body) < 0) {
        printf("Error sending email.\n");
        return -1;
    }

    printf("Email sent successfully.\n");

    return 0;
}