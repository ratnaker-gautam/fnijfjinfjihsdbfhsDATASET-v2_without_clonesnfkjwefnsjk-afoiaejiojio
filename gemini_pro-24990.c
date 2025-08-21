//GEMINI-pro DATASET v1.0 Category: Building a POP3 Client ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define POP3_PORT 110

int main() {
    // Create a socket.
    int sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock == -1) {
        perror("socket");
        return EXIT_FAILURE;
    }

    // Connect to the POP3 server.
    struct sockaddr_in server_addr;
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(POP3_PORT);
    server_addr.sin_addr.s_addr = inet_addr("127.0.0.1");
    if (connect(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1) {
        perror("connect");
        return EXIT_FAILURE;
    }

    // Receive the welcome message from the server.
    char buf[1024];
    if (recv(sock, buf, sizeof(buf), 0) == -1) {
        perror("recv");
        return EXIT_FAILURE;
    }
    printf("%s", buf);

    // Send the USER command to the server.
    sprintf(buf, "USER username\r\n");
    if (send(sock, buf, strlen(buf), 0) == -1) {
        perror("send");
        return EXIT_FAILURE;
    }

    // Receive the response from the server.
    if (recv(sock, buf, sizeof(buf), 0) == -1) {
        perror("recv");
        return EXIT_FAILURE;
    }
    printf("%s", buf);

    // Send the PASS command to the server.
    sprintf(buf, "PASS password\r\n");
    if (send(sock, buf, strlen(buf), 0) == -1) {
        perror("send");
        return EXIT_FAILURE;
    }

    // Receive the response from the server.
    if (recv(sock, buf, sizeof(buf), 0) == -1) {
        perror("recv");
        return EXIT_FAILURE;
    }
    printf("%s", buf);

    // Send the LIST command to the server.
    if (send(sock, "LIST\r\n", 6, 0) == -1) {
        perror("send");
        return EXIT_FAILURE;
    }

    // Receive the response from the server.
    while (1) {
        if (recv(sock, buf, sizeof(buf), 0) == -1) {
            perror("recv");
            return EXIT_FAILURE;
        }
        if (strcmp(buf, ".\r\n") == 0) {
            break;
        }
        printf("%s", buf);
    }

    // Send the QUIT command to the server.
    if (send(sock, "QUIT\r\n", 6, 0) == -1) {
        perror("send");
        return EXIT_FAILURE;
    }

    // Close the socket.
    close(sock);

    return EXIT_SUCCESS;
}