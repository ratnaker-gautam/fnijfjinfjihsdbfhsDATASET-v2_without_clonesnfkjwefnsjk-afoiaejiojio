//Falcon-180B DATASET v1.0 Category: Building a SMTP Client ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <netinet/in.h>
#include <unistd.h>
#include <fcntl.h>

#define SERVER "localhost"
#define PORT 25

// Function to send email
int send_email(int sock) {
    char buffer[1024];
    char *message = "To: recipient@example.com\r\n"
                    "Subject: Test Email\r\n"
                    "\r\n"
                    "This is a test email sent from a SMTP client.\r\n";

    send(sock, message, strlen(message), 0);

    while (1) {
        memset(buffer, 0, sizeof(buffer));
        int bytes_received = recv(sock, buffer, sizeof(buffer), 0);

        if (bytes_received <= 0) {
            break;
        }

        printf("Received: %s\n", buffer);
    }

    close(sock);
    return 0;
}

// Function to establish connection with SMTP server
int establish_connection(char *server, int port) {
    int sock = socket(AF_INET, SOCK_STREAM, 0);

    if (sock == -1) {
        printf("Error creating socket\n");
        return -1;
    }

    struct sockaddr_in server_addr;
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(port);
    inet_pton(AF_INET, server, &server_addr.sin_addr);

    if (connect(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1) {
        printf("Error connecting to server\n");
        close(sock);
        return -1;
    }

    return sock;
}

int main() {
    int sock = establish_connection(SERVER, PORT);

    if (sock!= -1) {
        send_email(sock);
    }

    return 0;
}