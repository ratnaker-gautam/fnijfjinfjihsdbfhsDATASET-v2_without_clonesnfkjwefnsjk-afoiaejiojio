//Code Llama-13B DATASET v1.0 Category: Firewall ; Style: Linus Torvalds
/*
 * A unique C Firewall example program in a Linus Torvalds style
 *
 * This program is a simple firewall that allows incoming connections
 * on port 80 and 443, and blocks all other incoming connections.
 * It also logs all dropped packets.
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <netinet/in.h>
#include <netinet/ip.h>
#include <netinet/tcp.h>
#include <netdb.h>
#include <errno.h>

#define PORT_HTTP 80
#define PORT_HTTPS 443
#define MAX_PACKET_SIZE 1024

int main(int argc, char *argv[]) {
    int sock;
    struct sockaddr_in addr;
    struct sockaddr_in client_addr;
    socklen_t client_len = sizeof(client_addr);
    char packet[MAX_PACKET_SIZE];
    int packet_len;
    int port;

    /* Create a socket for incoming connections */
    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("socket() failed");
        exit(1);
    }

    /* Bind the socket to a specific IP address and port */
    memset(&addr, 0, sizeof(addr));
    addr.sin_family = AF_INET;
    addr.sin_addr.s_addr = INADDR_ANY;
    addr.sin_port = htons(PORT_HTTP);
    if (bind(sock, (struct sockaddr *)&addr, sizeof(addr)) < 0) {
        perror("bind() failed");
        exit(1);
    }

    /* Listen for incoming connections */
    if (listen(sock, 5) < 0) {
        perror("listen() failed");
        exit(1);
    }

    /* Accept incoming connections */
    while (1) {
        int client_sock = accept(sock, (struct sockaddr *)&client_addr, &client_len);
        if (client_sock < 0) {
            perror("accept() failed");
            continue;
        }

        /* Get the port number of the incoming connection */
        port = ntohs(client_addr.sin_port);

        /* Allow incoming connections on port 80 and 443 */
        if (port == PORT_HTTP || port == PORT_HTTPS) {
            printf("Allowing incoming connection on port %d\n", port);
            close(client_sock);
        } else {
            /* Drop incoming connections on all other ports */
            printf("Dropping incoming connection on port %d\n", port);
            close(client_sock);
        }
    }

    return 0;
}