//LLAMA2-13B DATASET v1.0 Category: Port Scanner ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define MAX_HOSTNAME_LEN 1024
#define MAX_PORTS 65536

struct hostent {
    char *hostname;
    int port;
};

int main(void) {
    int sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("socket creation failed");
        exit(EXIT_FAILURE);
    }

    struct hostent *host_list = malloc(sizeof(struct hostent) * MAX_PORTS);
    if (host_list == NULL) {
        perror("memory allocation failed");
        exit(EXIT_FAILURE);
    }

    char *host_str = "localhost";
    int port_start = 1;
    int port_end = MAX_PORTS;

    while (port_start <= port_end) {
        int port = port_start;
        socklen_t addrlen = sizeof(struct sockaddr_in);
        struct sockaddr_in server_addr;

        // Create a socket address structure
        server_addr.sin_family = AF_INET;
        server_addr.sin_port = htons(port);
        inet_pton(AF_INET, host_str, &server_addr.sin_addr);

        // Connect to the server
        if (connect(sock, (struct sockaddr *)&server_addr, addrlen) < 0) {
            perror("connection failed");
            continue;
        }

        // Send a request to the server
        char request[] = "GET / HTTP/1.1\r\nHost: ";
        send(sock, request, strlen(request), 0);

        // Receive the response from the server
        char buffer[1024];
        recv(sock, buffer, 1024, 0);

        // Print the response
        printf("Received response from %s:%d: %s\n",
               inet_ntoa(server_addr.sin_addr), ntohs(server_addr.sin_port), buffer);

        // Check if the response contains the word "welcome"
        if (strstr(buffer, "welcome") != NULL) {
            host_list[port].hostname = host_str;
            host_list[port].port = port;
            break;
        }

        port++;
    }

    // Print the list of hosts and ports
    for (int i = 0; i < MAX_PORTS; i++) {
        if (host_list[i].hostname != NULL) {
            printf("Host: %s, Port: %d\n", host_list[i].hostname, host_list[i].port);
        }
    }

    // Close the socket
    close(sock);

    return 0;
}