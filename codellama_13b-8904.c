//Code Llama-13B DATASET v1.0 Category: Socket programming ; Style: Linus Torvalds
/*
 * Example socket programming program in the style of Linus Torvalds
 *
 * This program creates a TCP socket, binds it to a local address,
 * and listens for incoming connections. When a connection is
 * established, the program sends a message to the client and
 * receives a message back. The program then closes the socket
 * and exits.
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>

#define PORT 8080
#define MAXBUF 1024

int main(void)
{
    int sock, new_sock, ret;
    struct sockaddr_in addr, client_addr;
    socklen_t client_len;
    char buf[MAXBUF];

    /* Create a TCP socket */
    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("socket");
        exit(1);
    }

    /* Bind the socket to a local address */
    addr.sin_family = AF_INET;
    addr.sin_addr.s_addr = htonl(INADDR_ANY);
    addr.sin_port = htons(PORT);
    ret = bind(sock, (struct sockaddr *)&addr, sizeof(addr));
    if (ret < 0) {
        perror("bind");
        exit(1);
    }

    /* Listen for incoming connections */
    ret = listen(sock, 3);
    if (ret < 0) {
        perror("listen");
        exit(1);
    }

    /* Accept an incoming connection */
    client_len = sizeof(client_addr);
    new_sock = accept(sock, (struct sockaddr *)&client_addr, &client_len);
    if (new_sock < 0) {
        perror("accept");
        exit(1);
    }

    /* Send a message to the client */
    strcpy(buf, "Hello, client!");
    ret = send(new_sock, buf, strlen(buf), 0);
    if (ret < 0) {
        perror("send");
        exit(1);
    }

    /* Receive a message from the client */
    ret = recv(new_sock, buf, MAXBUF, 0);
    if (ret < 0) {
        perror("recv");
        exit(1);
    }

    /* Print the received message */
    printf("Received: %s\n", buf);

    /* Close the socket */
    close(sock);
    close(new_sock);

    return 0;
}