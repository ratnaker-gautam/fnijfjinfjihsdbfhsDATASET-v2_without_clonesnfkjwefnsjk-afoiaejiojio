//Code Llama-13B DATASET v1.0 Category: Building a IMAP Client ; Style: multivariable
/*
 * A IMAP Client example program in a multivariable style
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <netinet/in.h>
#include <sys/socket.h>

#define PORT 143
#define BUFLEN 512

int main(void) {
    int sock, n;
    char recvbuf[BUFLEN];
    struct sockaddr_in serv_addr;

    // create socket
    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("Error creating socket");
        exit(1);
    }

    // set up server address
    memset(&serv_addr, 0, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_port = htons(PORT);
    if (inet_pton(AF_INET, "127.0.0.1", &serv_addr.sin_addr) <= 0) {
        perror("Error setting up server address");
        exit(1);
    }

    // connect to server
    if (connect(sock, (struct sockaddr *) &serv_addr, sizeof(serv_addr)) < 0) {
        perror("Error connecting to server");
        exit(1);
    }

    // send a greeting to the server
    if (send(sock, "HELO example.com\r\n", 14, 0) < 0) {
        perror("Error sending greeting to server");
        exit(1);
    }

    // receive a response from the server
    n = recv(sock, recvbuf, BUFLEN, 0);
    if (n < 0) {
        perror("Error receiving response from server");
        exit(1);
    }
    printf("Response from server: %s\n", recvbuf);

    // close socket
    close(sock);

    return 0;
}