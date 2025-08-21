//Falcon2-11B DATASET v1.0 Category: Building a SMTP Client ; Style: complex
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <sys/types.h>
#include <netinet/in.h>
#include <netdb.h>
#include <errno.h>
#include <sys/socket.h>
#include <arpa/inet.h>

#define MAX_LINE 1024

void sendMail(char* hostname, int port, char* username, char* password, char* to, char* subject, char* body) {
    int socket_fd, send_fd;
    struct sockaddr_in server_addr, client_addr;
    struct hostent *server;
    char buffer[MAX_LINE];
    int len = strlen(body);

    // Create socket
    if ((socket_fd = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
        perror("Socket creation error");
        exit(1);
    }

    // Connect to server
    if (connect(socket_fd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("Connection failed");
        exit(1);
    }

    // Login to server
    if (send(socket_fd, "AUTH LOGIN", strlen("AUTH LOGIN"), 0) < 0) {
        perror("Sending AUTH LOGIN failed");
        exit(1);
    }
    if (send(socket_fd, username, strlen(username), 0) < 0) {
        perror("Sending username failed");
        exit(1);
    }
    if (send(socket_fd, password, strlen(password), 0) < 0) {
        perror("Sending password failed");
        exit(1);
    }

    // Send email
    sprintf(buffer, "MAIL FROM:<%s>\r\n", username);
    if (send(socket_fd, buffer, strlen(buffer), 0) < 0) {
        perror("Sending MAIL FROM failed");
        exit(1);
    }
    sprintf(buffer, "RCPT TO:<%s>\r\n", to);
    if (send(socket_fd, buffer, strlen(buffer), 0) < 0) {
        perror("Sending RCPT TO failed");
        exit(1);
    }
    sprintf(buffer, "DATA\r\n");
    if (send(socket_fd, buffer, strlen(buffer), 0) < 0) {
        perror("Sending DATA failed");
        exit(1);
    }
    sprintf(buffer, "From: %s\r\n", username);
    if (send(socket_fd, buffer, strlen(buffer), 0) < 0) {
        perror("Sending From failed");
        exit(1);
    }
    sprintf(buffer, "To: %s\r\n", to);
    if (send(socket_fd, buffer, strlen(buffer), 0) < 0) {
        perror("Sending To failed");
        exit(1);
    }
    sprintf(buffer, "Subject: %s\r\n", subject);
    if (send(socket_fd, buffer, strlen(buffer), 0) < 0) {
        perror("Sending Subject failed");
        exit(1);
    }
    sprintf(buffer, "Content-Type: text/plain\r\n\r\n%s", body);
    if (send(socket_fd, buffer, len, 0) < 0) {
        perror("Sending message body failed");
        exit(1);
    }

    // Send end of message
    sprintf(buffer, ".\r\n");
    if (send(socket_fd, buffer, strlen(buffer), 0) < 0) {
        perror("Sending. failed");
        exit(1);
    }

    // Close socket
    if (send(socket_fd, "QUIT", strlen("QUIT"), 0) < 0) {
        perror("Sending QUIT failed");
        exit(1);
    }
    close(socket_fd);
}

int main() {
    char hostname[] = "smtp.example.com";
    int port = 587;
    char username[] = "sender@example.com";
    char password[] = "yourpassword";
    char to[] = "recipient@example.com";
    char subject[] = "Test Email";
    char body[] = "This is a test email body";

    sendMail(hostname, port, username, password, to, subject, body);

    return 0;
}