//GEMINI-pro DATASET v1.0 Category: Simple HTTP Proxy ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <netdb.h>

#define DEFAULT_PORT    80
#define MAX_BUFFER  4096


int main(int argc, char **argv) {
    int s, c;
    struct sockaddr_in s_addr, c_addr;
    char buffer[MAX_BUFFER];
    char request[MAX_BUFFER];
    char response[MAX_BUFFER];
    int n, r, len;

    // Create a socket
    s = socket(AF_INET, SOCK_STREAM, 0);
    if (s == -1) {
        perror("socket");
        exit(1);
    }

    // Set socket options
    int optval = 1;
    setsockopt(s, SOL_SOCKET, SO_REUSEADDR, &optval, sizeof(optval));

    // Bind the socket to an address
    memset(&s_addr, 0, sizeof(s_addr));
    s_addr.sin_family = AF_INET;
    s_addr.sin_port = htons(DEFAULT_PORT);
    s_addr.sin_addr.s_addr = INADDR_ANY;
    if (bind(s, (struct sockaddr *) &s_addr, sizeof(s_addr)) == -1) {
        perror("bind");
        exit(1);
    }

    // Listen for incoming connections
    if (listen(s, 5) == -1) {
        perror("listen");
        exit(1);
    }

    // Loop forever, accepting connections and proxying requests
    while (1) {
        // Accept an incoming connection
        len = sizeof(c_addr);
        c = accept(s, (struct sockaddr *) &c_addr, &len);
        if (c == -1) {
            perror("accept");
            continue;
        }

        // Read the request from the client
        n = read(c, request, MAX_BUFFER);
        if (n <= 0) {
            perror("read");
            close(c);
            continue;
        }

        // Parse the request
        char *host = strstr(request, "Host:");
        if (host == NULL) {
            printf("Malformed request\n");
            close(c);
            continue;
        }
        host += 6;
        while (*host == ' ') {
            host++;
        }
        char *end = strchr(host, '\n');
        *end = '\0';

        // Connect to the remote server
        struct hostent *h = gethostbyname(host);
        if (h == NULL) {
            printf("Host not found\n");
            close(c);
            continue;
        }
        struct sockaddr_in r_addr;
        memset(&r_addr, 0, sizeof(r_addr));
        r_addr.sin_family = AF_INET;
        r_addr.sin_port = htons(DEFAULT_PORT);
        r_addr.sin_addr = *(struct in_addr *)h->h_addr;

        r = socket(AF_INET, SOCK_STREAM, 0);
        if (r == -1) {
            perror("socket");
            close(c);
            continue;
        }

        if (connect(r, (struct sockaddr *) &r_addr, sizeof(r_addr)) == -1) {
            perror("connect");
            close(c);
            continue;
        }

        // Send the request to the remote server
        if (write(r, request, n) == -1) {
            perror("write");
            close(c);
            close(r);
            continue;
        }

        // Read the response from the remote server
        n = read(r, response, MAX_BUFFER);
        if (n <= 0) {
            perror("read");
            close(c);
            close(r);
            continue;
        }

        // Send the response to the client
        if (write(c, response, n) == -1) {
            perror("write");
            close(c);
            close(r);
            continue;
        }

        // Close the connections
        close(c);
        close(r);
    }

    return 0;
}