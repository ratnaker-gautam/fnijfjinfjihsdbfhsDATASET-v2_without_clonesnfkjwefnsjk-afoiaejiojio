//GEMINI-pro DATASET v1.0 Category: Email Client ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 25

int main(int argc, char **argv) {
    if (argc != 4) {
        printf("Usage: %s <server> <username> <password>\n", argv[0]);
        return EXIT_FAILURE;
    }

    // Create a socket
    int sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("socket");
        return EXIT_FAILURE;
    }

    // Connect to the server
    struct sockaddr_in server_addr;
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(PORT);
    server_addr.sin_addr.s_addr = inet_addr(argv[1]);

    if (connect(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("connect");
        return EXIT_FAILURE;
    }

    // Send the EHLO command
    char buf[1024];
    snprintf(buf, sizeof(buf), "EHLO %s\r\n", argv[1]);
    if (send(sock, buf, strlen(buf), 0) < 0) {
        perror("send");
        return EXIT_FAILURE;
    }

    // Receive the server's response
    if (recv(sock, buf, sizeof(buf), 0) < 0) {
        perror("recv");
        return EXIT_FAILURE;
    }

    // Check for the 250 OK response
    if (strncmp(buf, "250 OK", 6) != 0) {
        printf("Error: %s\n", buf);
        return EXIT_FAILURE;
    }

    // Send the AUTH LOGIN command
    snprintf(buf, sizeof(buf), "AUTH LOGIN\r\n");
    if (send(sock, buf, strlen(buf), 0) < 0) {
        perror("send");
        return EXIT_FAILURE;
    }

    // Receive the server's response
    if (recv(sock, buf, sizeof(buf), 0) < 0) {
        perror("recv");
        return EXIT_FAILURE;
    }

    // Check for the 334 VXNlcm5hbWU6 response
    if (strncmp(buf, "334 VXNlcm5hbWU6", 16) != 0) {
        printf("Error: %s\n", buf);
        return EXIT_FAILURE;
    }

    // Send the username
    snprintf(buf, sizeof(buf), "%s\r\n", argv[2]);
    if (send(sock, buf, strlen(buf), 0) < 0) {
        perror("send");
        return EXIT_FAILURE;
    }

    // Receive the server's response
    if (recv(sock, buf, sizeof(buf), 0) < 0) {
        perror("recv");
        return EXIT_FAILURE;
    }

    // Check for the 334 UGFzc3dvcmQ6 response
    if (strncmp(buf, "334 UGFzc3dvcmQ6", 16) != 0) {
        printf("Error: %s\n", buf);
        return EXIT_FAILURE;
    }

    // Send the password
    snprintf(buf, sizeof(buf), "%s\r\n", argv[3]);
    if (send(sock, buf, strlen(buf), 0) < 0) {
        perror("send");
        return EXIT_FAILURE;
    }

    // Receive the server's response
    if (recv(sock, buf, sizeof(buf), 0) < 0) {
        perror("recv");
        return EXIT_FAILURE;
    }

    // Check for the 235 Authentication successful response
    if (strncmp(buf, "235 Authentication successful", 27) != 0) {
        printf("Error: %s\n", buf);
        return EXIT_FAILURE;
    }

    // Send the MAIL FROM command
    snprintf(buf, sizeof(buf), "MAIL FROM: <%s>\r\n", argv[2]);
    if (send(sock, buf, strlen(buf), 0) < 0) {
        perror("send");
        return EXIT_FAILURE;
    }

    // Receive the server's response
    if (recv(sock, buf, sizeof(buf), 0) < 0) {
        perror("recv");
        return EXIT_FAILURE;
    }

    // Check for the 250 OK response
    if (strncmp(buf, "250 OK", 6) != 0) {
        printf("Error: %s\n", buf);
        return EXIT_FAILURE;
    }

    // Send the RCPT TO command
    snprintf(buf, sizeof(buf), "RCPT TO: <%s>\r\n", argv[3]);
    if (send(sock, buf, strlen(buf), 0) < 0) {
        perror("send");
        return EXIT_FAILURE;
    }

    // Receive the server's response
    if (recv(sock, buf, sizeof(buf), 0) < 0) {
        perror("recv");
        return EXIT_FAILURE;
    }

    // Check for the 250 OK response
    if (strncmp(buf, "250 OK", 6) != 0) {
        printf("Error: %s\n", buf);
        return EXIT_FAILURE;
    }

    // Send the DATA command
    snprintf(buf, sizeof(buf), "DATA\r\n");
    if (send(sock, buf, strlen(buf), 0) < 0) {
        perror("send");
        return EXIT_FAILURE;
    }

    // Receive the server's response
    if (recv(sock, buf, sizeof(buf), 0) < 0) {
        perror("recv");
        return EXIT_FAILURE;
    }

    // Check for the 354 Start mail input; end with <CRLF>.<CRLF> response
    if (strncmp(buf, "354 Start mail input; end with <CRLF>.<CRLF>", 44) != 0) {
        printf("Error: %s\n", buf);
        return EXIT_FAILURE;
    }

    // Send the email body
    snprintf(buf, sizeof(buf), "Subject: %s\r\n\r\n%s", argv[4], argv[5]);
    if (send(sock, buf, strlen(buf), 0) < 0) {
        perror("send");
        return EXIT_FAILURE;
    }

    // Send the end of message marker
    snprintf(buf, sizeof(buf), "\r\n.\r\n");
    if (send(sock, buf, strlen(buf), 0) < 0) {
        perror("send");
        return EXIT_FAILURE;
    }

    // Receive the server's response
    if (recv(sock, buf, sizeof(buf), 0) < 0) {
        perror("recv");
        return EXIT_FAILURE;
    }

    // Check for the 250 OK response
    if (strncmp(buf, "250 OK", 6) != 0) {
        printf("Error: %s\n", buf);
        return EXIT_FAILURE;
    }

    // Send the QUIT command
    snprintf(buf, sizeof(buf), "QUIT\r\n");
    if (send(sock, buf, strlen(buf), 0) < 0) {
        perror("send");
        return EXIT_FAILURE;
    }

    // Receive the server's response
    if (recv(sock, buf, sizeof(buf), 0) < 0) {
        perror("recv");
        return EXIT_FAILURE;
    }

    // Check for the 221 Goodbye response
    if (strncmp(buf, "221 Goodbye", 11) != 0) {
        printf("Error: %s\n", buf);
        return EXIT_FAILURE;
    }

    // Close the socket
    close(sock);

    return EXIT_SUCCESS;
}