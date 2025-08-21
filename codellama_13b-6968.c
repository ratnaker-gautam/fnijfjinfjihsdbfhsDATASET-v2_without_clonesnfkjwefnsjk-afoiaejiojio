//Code Llama-13B DATASET v1.0 Category: Building a POP3 Client ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <netdb.h>
#include <unistd.h>

#define POP3_PORT 110

int main(int argc, char *argv[]) {
    int sock, n, len;
    struct sockaddr_in server;
    char buf[1024];

    // Check the command-line arguments
    if (argc != 3) {
        fprintf(stderr, "Usage: %s <server> <username>\n", argv[0]);
        exit(1);
    }

    // Create a socket
    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("socket");
        exit(1);
    }

    // Set up the server address
    memset(&server, 0, sizeof(server));
    server.sin_family = AF_INET;
    server.sin_addr.s_addr = inet_addr(argv[1]);
    server.sin_port = htons(POP3_PORT);

    // Connect to the server
    if (connect(sock, (struct sockaddr *)&server, sizeof(server)) < 0) {
        perror("connect");
        exit(1);
    }

    // Send the username
    n = snprintf(buf, sizeof(buf), "%s\r\n", argv[2]);
    if (n < 0 || n >= sizeof(buf)) {
        fprintf(stderr, "Error formatting username\n");
        exit(1);
    }
    if (write(sock, buf, n) < 0) {
        perror("write");
        exit(1);
    }

    // Read the response
    n = read(sock, buf, sizeof(buf) - 1);
    if (n < 0) {
        perror("read");
        exit(1);
    }
    buf[n] = '\0';

    // Print the response
    printf("%s\n", buf);

    // Close the socket
    close(sock);

    return 0;
}