//GEMINI-pro DATASET v1.0 Category: Building a POP3 Client ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>

#define POP3_PORT 110

int main(int argc, char **argv) {
    if (argc != 3) {
        fprintf(stderr, "Usage: %s <hostname> <username>\n", argv[0]);
        return EXIT_FAILURE;
    }

    // Create a socket for the POP3 connection
    int sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock == -1) {
        perror("socket");
        return EXIT_FAILURE;
    }

    // Connect to the POP3 server
    struct sockaddr_in server_addr;
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(POP3_PORT);
    server_addr.sin_addr.s_addr = inet_addr(argv[1]);
    if (connect(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1) {
        perror("connect");
        return EXIT_FAILURE;
    }

    // Send the USER command
    char buf[1024];
    sprintf(buf, "USER %s\r\n", argv[2]);
    if (send(sock, buf, strlen(buf), 0) == -1) {
        perror("send");
        return EXIT_FAILURE;
    }

    // Receive the response from the server
    if (recv(sock, buf, sizeof(buf), 0) == -1) {
        perror("recv");
        return EXIT_FAILURE;
    }

    // Check the response code
    if (strncmp(buf, "+OK", 3) != 0) {
        fprintf(stderr, "Error: %s", buf);
        return EXIT_FAILURE;
    }

    // Send the PASS command
    sprintf(buf, "PASS %s\r\n", argv[2]);
    if (send(sock, buf, strlen(buf), 0) == -1) {
        perror("send");
        return EXIT_FAILURE;
    }

    // Receive the response from the server
    if (recv(sock, buf, sizeof(buf), 0) == -1) {
        perror("recv");
        return EXIT_FAILURE;
    }

    // Check the response code
    if (strncmp(buf, "+OK", 3) != 0) {
        fprintf(stderr, "Error: %s", buf);
        return EXIT_FAILURE;
    }

    // Send the LIST command
    sprintf(buf, "LIST\r\n");
    if (send(sock, buf, strlen(buf), 0) == -1) {
        perror("send");
        return EXIT_FAILURE;
    }

    // Receive the response from the server
    char *ptr = buf;
    int n = 0;
    while (ptr != NULL) {
        ptr = strstr(ptr, "\r\n");
        if (ptr != NULL) {
            *ptr = '\0';
            printf("%s\n", buf);
            n++;
            ptr += 2;
        }
    }

    // Send the QUIT command
    sprintf(buf, "QUIT\r\n");
    if (send(sock, buf, strlen(buf), 0) == -1) {
        perror("send");
        return EXIT_FAILURE;
    }

    // Close the socket
    close(sock);

    return EXIT_SUCCESS;
}