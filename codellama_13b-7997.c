//Code Llama-13B DATASET v1.0 Category: Building a POP3 Client ; Style: light-weight
/*
 * Building a POP3 Client example program in a light-weight style
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <netinet/in.h>
#include <netdb.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>

#define POP3_PORT 110
#define BUFFER_SIZE 1024

int main(int argc, char *argv[]) {
    struct sockaddr_in server_addr;
    int sock;
    char *host;
    char *username;
    char *password;
    char buffer[BUFFER_SIZE];
    char response[BUFFER_SIZE];
    int n;

    /* Check command line arguments */
    if (argc != 4) {
        fprintf(stderr, "Usage: %s <host> <username> <password>\n", argv[0]);
        exit(1);
    }
    host = argv[1];
    username = argv[2];
    password = argv[3];

    /* Create a socket */
    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("socket() failed");
        exit(1);
    }

    /* Set up the server address */
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(POP3_PORT);
    server_addr.sin_addr.s_addr = inet_addr(host);

    /* Connect to the server */
    if (connect(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("connect() failed");
        exit(1);
    }

    /* Send the username and password to the server */
    sprintf(buffer, "USER %s\r\n", username);
    send(sock, buffer, strlen(buffer), 0);
    sprintf(buffer, "PASS %s\r\n", password);
    send(sock, buffer, strlen(buffer), 0);

    /* Read the server response */
    n = recv(sock, response, BUFFER_SIZE, 0);
    if (n < 0) {
        perror("recv() failed");
        exit(1);
    }
    printf("Server response: %s\n", response);

    /* Send the QUIT command to the server */
    sprintf(buffer, "QUIT\r\n");
    send(sock, buffer, strlen(buffer), 0);

    /* Close the socket */
    close(sock);

    return 0;
}