//LLAMA2-13B DATASET v1.0 Category: Port Scanner ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT_RANGE 1024  // range of ports to scan (1024-65535)
#define MAX_HOST_LEN 64    // maximum length of hostname

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Usage: %s <host>\n", argv[0]);
        return 1;
    }

    char *host = argv[1];
    int port, i, j;

    // create a socket
    int sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("socket() failed");
        return 2;
    }

    // set address family and socket type
    struct sockaddr_in server_addr;
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(0); // any port
    server_addr.sin_addr.s_addr = inet_addr(host);

    // connect to the host
    if (connect(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("connect() failed");
        close(sock);
        return 3;
    }

    // iterate over the port range
    for (port = 1; port < PORT_RANGE; port++) {
        // send a SYN packet to the host
        struct sockaddr_in client_addr;
        client_addr.sin_family = AF_INET;
        client_addr.sin_port = htons(port);
        client_addr.sin_addr.s_addr = server_addr.sin_addr.s_addr;
        sendto(sock, &client_addr, sizeof(client_addr), 0, (struct sockaddr *)&server_addr, sizeof(server_addr));

        // wait for a response (if any)
        char buffer[1024];
        socklen_t len = sizeof(buffer);
        recvfrom(sock, buffer, len, 0, (struct sockaddr *)&server_addr, &len);

        // print the response (if any)
        if (len > 0) {
            printf("Received response from %s on port %d:\n", host, ntohs(client_addr.sin_port));
            printf("--------------------------------------------------------------------------------\n");
            printf("%s\n", buffer);
        }
    }

    // close the socket
    close(sock);

    return 0;
}