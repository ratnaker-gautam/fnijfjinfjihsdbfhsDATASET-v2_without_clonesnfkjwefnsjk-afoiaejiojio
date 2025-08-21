//LLAMA2-13B DATASET v1.0 Category: Email Client ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 25
#define HOST "smtp.example.com"

typedef struct {
    char *name;
    char *email;
} user_t;

user_t users[] = {
    {"John Doe", "johndoe@example.com"},
    {"Jane Doe", "janedoe@example.com"},
    {"Bob Smith", "bobsmith@example.com"}
};

int main() {
    int sock;
    struct sockaddr_in server_addr;
    char buffer[256];
    int recv_len;

    // Create socket
    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("socket failed");
        exit(1);
    }

    // Set up server address
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(PORT);
    inet_pton(AF_INET, HOST, &server_addr.sin_addr);

    // Connect to server
    if (connect(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("connect failed");
        exit(1);
    }

    // Send email
    printf("Sending email to %s...\n", users[0].name);
    send(sock, "HELO retro_email_client\r\n", 13, 0);
    send(sock, "MAIL FROM:<%s@example.com>\r\n", users[0].email, 0);
    send(sock, "RCPT TO:<%s@example.com>\r\n", users[0].name, 0);
    send(sock, "DATA\r\n", 4, 0);
    send(sock, "Subject: This is a retro email client\r\n", 24, 0);
    send(sock, "Content-Type: text/plain; charset=us-ascii\r\n", 27, 0);
    send(sock, "This is a retro email client, written in C and using a socket\r\n", 34, 0);
    send(sock, "\r\n.", 3, 0);
    send(sock, "\r\n.", 3, 0);
    send(sock, "\r\n.", 3, 0);
    send(sock, "\r\n.", 3, 0);

    // Receive email
    recv_len = recv(sock, buffer, 256, 0);
    if (recv_len < 0) {
        perror("recv failed");
        exit(1);
    }
    printf("Received email from %s:\n%s\n", users[0].name, buffer);

    // Close socket
    close(sock);

    return 0;
}