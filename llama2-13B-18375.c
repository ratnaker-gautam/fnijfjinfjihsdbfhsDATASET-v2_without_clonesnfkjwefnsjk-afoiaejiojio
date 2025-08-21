//LLAMA2-13B DATASET v1.0 Category: Email Client ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 25

int main() {
    int sock, cli_sock;
    struct sockaddr_in server, client;
    char buffer[256];
    int recv_len, send_len;

    // Connect to the server
    sock = socket(AF_INET, SOCK_STREAM, 0);
    memset(&server, 0, sizeof(server));
    server.sin_family = AF_INET;
    server.sin_addr.s_addr = inet_addr("smtp.gmail.com");
    server.sin_port = htons(PORT);
    connect(sock, (struct sockaddr *)&server, sizeof(server));

    // Greet the server
    send_len = strlen("HELO grateful-client\r\n");
    send(sock, "HELO grateful-client\r\n", send_len, 0);
    recv_len = recv(sock, buffer, 256, 0);
    printf("Server greeting: %s\n", buffer);

    // Authenticate with the server
    send_len = strlen("AUTH LOGIN\r\n");
    send(sock, "AUTH LOGIN\r\n", send_len, 0);
    recv_len = recv(sock, buffer, 256, 0);
    printf("Authentication response: %s\n", buffer);

    // Send email
    send_len = strlen("MAIL FROM:<grateful-client@example.com>\r\n");
    send(sock, "MAIL FROM:<grateful-client@example.com>\r\n", send_len, 0);
    recv_len = recv(sock, buffer, 256, 0);
    printf("Email sent: %s\n", buffer);

    // Close the connection
    send_len = strlen("QUIT\r\n");
    send(sock, "QUIT\r\n", send_len, 0);
    recv_len = recv(sock, buffer, 256, 0);
    printf("Connection closed: %s\n", buffer);

    close(sock);

    return 0;
}