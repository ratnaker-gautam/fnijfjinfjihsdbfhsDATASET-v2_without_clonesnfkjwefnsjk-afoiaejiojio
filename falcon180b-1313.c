//Falcon-180B DATASET v1.0 Category: Building a SMTP Client ; Style: happy
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <errno.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <unistd.h>
#include <ctype.h>

#define BUFFER_SIZE 1024
#define PORT 25

// Function to send email
void send_email(int sock) {
    char buffer[BUFFER_SIZE];
    char *msg = "HELO example.com\r\n";
    send(sock, msg, strlen(msg), 0);

    char hostname[256];
    gethostname(hostname, sizeof(hostname));
    sprintf(buffer, "MAIL FROM: <user@%s>\r\n", hostname);
    send(sock, buffer, strlen(buffer), 0);

    sprintf(buffer, "RCPT TO: <recipient@example.com>\r\n");
    send(sock, buffer, strlen(buffer), 0);

    sprintf(buffer, "DATA\r\n");
    send(sock, buffer, strlen(buffer), 0);

    sprintf(buffer, "Subject: Hello from SMTP Client\r\n");
    send(sock, buffer, strlen(buffer), 0);

    sprintf(buffer, "This is a test email sent from a SMTP client.\r\n");
    send(sock, buffer, strlen(buffer), 0);

    sprintf(buffer, ".\r\n");
    send(sock, buffer, strlen(buffer), 0);
}

// Function to receive email
void receive_email(int sock) {
    char buffer[BUFFER_SIZE];
    while (1) {
        memset(buffer, 0, BUFFER_SIZE);
        int bytes_received = recv(sock, buffer, BUFFER_SIZE, 0);
        if (bytes_received <= 0) {
            break;
        }
        printf("%s", buffer);
    }
}

int main() {
    int sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock == -1) {
        printf("Error: Could not create socket\n");
        exit(EXIT_FAILURE);
    }

    struct sockaddr_in server_addr;
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(PORT);
    inet_pton(AF_INET, "127.0.0.1", &server_addr.sin_addr);

    if (connect(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1) {
        printf("Error: Could not connect to server\n");
        exit(EXIT_FAILURE);
    }

    printf("Connected to server\n");

    send_email(sock);

    receive_email(sock);

    close(sock);

    return 0;
}