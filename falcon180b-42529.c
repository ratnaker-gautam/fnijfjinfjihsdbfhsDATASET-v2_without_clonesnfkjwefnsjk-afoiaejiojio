//Falcon-180B DATASET v1.0 Category: Building a SMTP Client ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <time.h>

#define SERVER "smtp.example.com"
#define PORT 587
#define USER "user@example.com"
#define PASS "password"
#define FROM "user@example.com"
#define TO "recipient@example.com"
#define SUBJECT "Test Email"
#define BODY "This is a test email sent from a SMTP client."

int main() {
    int sock;
    struct sockaddr_in server_addr;
    char buffer[1024];
    time_t current_time;
    struct tm *time_info;

    // Create socket
    if ((sock = socket(AF_INET, SOCK_STREAM, 0)) == 0) {
        printf("Error creating socket.\n");
        return 1;
    }

    // Set server address
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(PORT);
    inet_pton(AF_INET, SERVER, &server_addr.sin_addr);

    // Connect to server
    if (connect(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1) {
        printf("Error connecting to server.\n");
        return 1;
    }

    // Authenticate with server
    send(sock, "EHLO localhost\r\n", strlen("EHLO localhost\r\n"), 0);
    recv(sock, buffer, sizeof(buffer), 0);
    send(sock, "AUTH LOGIN\r\n", strlen("AUTH LOGIN\r\n"), 0);
    recv(sock, buffer, sizeof(buffer), 0);
    send(sock, (char *)USER, strlen(USER), 0);
    recv(sock, buffer, sizeof(buffer), 0);
    send(sock, (char *)PASS, strlen(PASS), 0);
    recv(sock, buffer, sizeof(buffer), 0);

    // Send email
    time(&current_time);
    time_info = localtime(&current_time);
    sprintf(buffer, "From: %s\r\nTo: %s\r\nSubject: %s\r\nDate: %s\r\n\r\n%s", FROM, TO, SUBJECT, asctime(time_info), BODY);
    send(sock, buffer, strlen(buffer), 0);

    // Close connection
    close(sock);

    return 0;
}