//LLAMA2-13B DATASET v1.0 Category: Email Client ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <netinet/in.h>
#include <arpa/telnet.h>

#define PORT 25
#define HOST "smtp.gmail.com"

int main() {
    int sock, conn_status, send_status, recv_status;
    struct sockaddr_in server_addr;
    char buffer[256];
    char email_message[] = "Hello, this is a test email from a C program!";

    // Create a socket
    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("Socket creation failed");
        exit(1);
    }

    // Set up the server address
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(PORT);
    inet_pton(AF_INET, HOST, &server_addr.sin_addr);

    // Connect to the server
    conn_status = connect(sock, (struct sockaddr *)&server_addr, sizeof(server_addr));
    if (conn_status < 0) {
        perror("Connection failed");
        exit(1);
    }

    // Send the email message
    send_status = send(sock, email_message, strlen(email_message), 0);
    if (send_status < 0) {
        perror("Email sending failed");
        exit(1);
    }

    // Receive the response
    recv_status = recv(sock, buffer, 256, 0);
    if (recv_status < 0) {
        perror("Email receiving failed");
        exit(1);
    }

    // Print the response
    printf("%s\n", buffer);

    // Close the socket
    close(sock);

    return 0;
}