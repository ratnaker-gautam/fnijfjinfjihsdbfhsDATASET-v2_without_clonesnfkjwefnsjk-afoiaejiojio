//Code Llama-13B DATASET v1.0 Category: Building a SMTP Client ; Style: intelligent
// SMTP Client Example Program

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <unistd.h>

// Constants
const int PORT = 25;
const int BUFFER_SIZE = 1024;
const char* HOST = "smtp.example.com";
const char* FROM = "from@example.com";
const char* TO = "to@example.com";
const char* SUBJECT = "Hello World!";
const char* MESSAGE = "This is a test message.";

int main() {
    // Create socket
    int sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("socket");
        return 1;
    }

    // Set up server address
    struct sockaddr_in server_addr;
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(PORT);
    if (inet_pton(AF_INET, HOST, &server_addr.sin_addr) <= 0) {
        perror("inet_pton");
        return 1;
    }

    // Connect to server
    if (connect(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("connect");
        return 1;
    }

    // Send HELO command
    char helo_cmd[BUFFER_SIZE];
    snprintf(helo_cmd, BUFFER_SIZE, "HELO %s\r\n", HOST);
    if (send(sock, helo_cmd, strlen(helo_cmd), 0) < 0) {
        perror("send");
        return 1;
    }

    // Send MAIL FROM command
    char mail_from_cmd[BUFFER_SIZE];
    snprintf(mail_from_cmd, BUFFER_SIZE, "MAIL FROM:<%s>\r\n", FROM);
    if (send(sock, mail_from_cmd, strlen(mail_from_cmd), 0) < 0) {
        perror("send");
        return 1;
    }

    // Send RCPT TO command
    char rcpt_to_cmd[BUFFER_SIZE];
    snprintf(rcpt_to_cmd, BUFFER_SIZE, "RCPT TO:<%s>\r\n", TO);
    if (send(sock, rcpt_to_cmd, strlen(rcpt_to_cmd), 0) < 0) {
        perror("send");
        return 1;
    }

    // Send DATA command
    char data_cmd[BUFFER_SIZE];
    snprintf(data_cmd, BUFFER_SIZE, "DATA\r\n");
    if (send(sock, data_cmd, strlen(data_cmd), 0) < 0) {
        perror("send");
        return 1;
    }

    // Send message
    char message[BUFFER_SIZE];
    snprintf(message, BUFFER_SIZE, "%s\r\n.\r\n", MESSAGE);
    if (send(sock, message, strlen(message), 0) < 0) {
        perror("send");
        return 1;
    }

    // Send QUIT command
    char quit_cmd[BUFFER_SIZE];
    snprintf(quit_cmd, BUFFER_SIZE, "QUIT\r\n");
    if (send(sock, quit_cmd, strlen(quit_cmd), 0) < 0) {
        perror("send");
        return 1;
    }

    // Close socket
    close(sock);

    return 0;
}