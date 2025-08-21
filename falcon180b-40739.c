//Falcon-180B DATASET v1.0 Category: TCP/IP Programming ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <netdb.h>

#define BUFFER_SIZE 1024

int main(int argc, char *argv[]) {
    int sock;
    struct sockaddr_in server_addr;
    char buffer[BUFFER_SIZE];
    int nbytes;
    int port = 8080;

    /* Create socket */
    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock == -1) {
        perror("socket failed");
        exit(EXIT_FAILURE);
    }

    /* Set server address */
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(port);
    inet_pton(AF_INET, "127.0.0.1", &server_addr.sin_addr);

    /* Connect to server */
    if (connect(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1) {
        perror("connect failed");
        exit(EXIT_FAILURE);
    }

    /* Send data */
    strcpy(buffer, "Hello, world!");
    nbytes = send(sock, buffer, strlen(buffer), 0);
    if (nbytes == -1) {
        perror("send failed");
        exit(EXIT_FAILURE);
    }

    /* Receive data */
    memset(buffer, 0, BUFFER_SIZE);
    nbytes = recv(sock, buffer, BUFFER_SIZE, 0);
    if (nbytes == -1) {
        perror("recv failed");
        exit(EXIT_FAILURE);
    }

    printf("Received: %s\n", buffer);

    /* Close socket */
    close(sock);

    return 0;
}