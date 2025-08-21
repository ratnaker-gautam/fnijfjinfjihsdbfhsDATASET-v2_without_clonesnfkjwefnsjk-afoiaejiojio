//GEMINI-pro DATASET v1.0 Category: Building a SMTP Client ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define SMTP_PORT 25

int main(int argc, char **argv) {
    if (argc != 5) {
        fprintf(stderr, "Usage: %s <server> <username> <password> <recipient>\n", argv[0]);
        return EXIT_FAILURE;
    }

    char *server = argv[1];
    char *username = argv[2];
    char *password = argv[3];
    char *recipient = argv[4];

    // Create a socket
    int sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd == -1) {
        perror("socket");
        return EXIT_FAILURE;
    }

    // Connect to the server
    struct sockaddr_in addr;
    addr.sin_family = AF_INET;
    addr.sin_port = htons(SMTP_PORT);
    addr.sin_addr.s_addr = inet_addr(server);
    if (connect(sockfd, (struct sockaddr *)&addr, sizeof(addr)) == -1) {
        perror("connect");
        close(sockfd);
        return EXIT_FAILURE;
    }

    // Receive the server's greeting
    char buf[1024];
    if (recv(sockfd, buf, sizeof(buf) - 1, 0) == -1) {
        perror("recv");
        close(sockfd);
        return EXIT_FAILURE;
    }
    printf("Server: %s\n", buf);

    // Send the EHLO command
    sprintf(buf, "EHLO %s\r\n", server);
    if (send(sockfd, buf, strlen(buf), 0) == -1) {
        perror("send");
        close(sockfd);
        return EXIT_FAILURE;
    }

    // Receive the server's response
    if (recv(sockfd, buf, sizeof(buf) - 1, 0) == -1) {
        perror("recv");
        close(sockfd);
        return EXIT_FAILURE;
    }
    printf("Server: %s\n", buf);

    // Send the AUTH LOGIN command
    sprintf(buf, "AUTH LOGIN\r\n");
    if (send(sockfd, buf, strlen(buf), 0) == -1) {
        perror("send");
        close(sockfd);
        return EXIT_FAILURE;
    }

    // Receive the server's response
    if (recv(sockfd, buf, sizeof(buf) - 1, 0) == -1) {
        perror("recv");
        close(sockfd);
        return EXIT_FAILURE;
    }
    printf("Server: %s\n", buf);

    // Send the username
    sprintf(buf, "%s\r\n", username);
    if (send(sockfd, buf, strlen(buf), 0) == -1) {
        perror("send");
        close(sockfd);
        return EXIT_FAILURE;
    }

    // Receive the server's response
    if (recv(sockfd, buf, sizeof(buf) - 1, 0) == -1) {
        perror("recv");
        close(sockfd);
        return EXIT_FAILURE;
    }
    printf("Server: %s\n", buf);

    // Send the password
    sprintf(buf, "%s\r\n", password);
    if (send(sockfd, buf, strlen(buf), 0) == -1) {
        perror("send");
        close(sockfd);
        return EXIT_FAILURE;
    }

    // Receive the server's response
    if (recv(sockfd, buf, sizeof(buf) - 1, 0) == -1) {
        perror("recv");
        close(sockfd);
        return EXIT_FAILURE;
    }
    printf("Server: %s\n", buf);

    // Send the MAIL FROM command
    sprintf(buf, "MAIL FROM: <%s>\r\n", username);
    if (send(sockfd, buf, strlen(buf), 0) == -1) {
        perror("send");
        close(sockfd);
        return EXIT_FAILURE;
    }

    // Receive the server's response
    if (recv(sockfd, buf, sizeof(buf) - 1, 0) == -1) {
        perror("recv");
        close(sockfd);
        return EXIT_FAILURE;
    }
    printf("Server: %s\n", buf);

    // Send the RCPT TO command
    sprintf(buf, "RCPT TO: <%s>\r\n", recipient);
    if (send(sockfd, buf, strlen(buf), 0) == -1) {
        perror("send");
        close(sockfd);
        return EXIT_FAILURE;
    }

    // Receive the server's response
    if (recv(sockfd, buf, sizeof(buf) - 1, 0) == -1) {
        perror("recv");
        close(sockfd);
        return EXIT_FAILURE;
    }
    printf("Server: %s\n", buf);

    // Send the DATA command
    sprintf(buf, "DATA\r\n");
    if (send(sockfd, buf, strlen(buf), 0) == -1) {
        perror("send");
        close(sockfd);
        return EXIT_FAILURE;
    }

    // Receive the server's response
    if (recv(sockfd, buf, sizeof(buf) - 1, 0) == -1) {
        perror("recv");
        close(sockfd);
        return EXIT_FAILURE;
    }
    printf("Server: %s\n", buf);

    // Send the email body
    char body[] = "This is the body of the email.\n";
    if (send(sockfd, body, strlen(body), 0) == -1) {
        perror("send");
        close(sockfd);
        return EXIT_FAILURE;
    }

    // Send the dot character to indicate the end of the email
    sprintf(buf, ".\r\n");
    if (send(sockfd, buf, strlen(buf), 0) == -1) {
        perror("send");
        close(sockfd);
        return EXIT_FAILURE;
    }

    // Receive the server's response
    if (recv(sockfd, buf, sizeof(buf) - 1, 0) == -1) {
        perror("recv");
        close(sockfd);
        return EXIT_FAILURE;
    }
    printf("Server: %s\n", buf);

    // Send the QUIT command
    sprintf(buf, "QUIT\r\n");
    if (send(sockfd, buf, strlen(buf), 0) == -1) {
        perror("send");
        close(sockfd);
        return EXIT_FAILURE;
    }

    // Receive the server's response
    if (recv(sockfd, buf, sizeof(buf) - 1, 0) == -1) {
        perror("recv");
        close(sockfd);
        return EXIT_FAILURE;
    }
    printf("Server: %s\n", buf);

    // Close the socket
    close(sockfd);

    return EXIT_SUCCESS;
}