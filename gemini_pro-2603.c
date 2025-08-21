//GEMINI-pro DATASET v1.0 Category: Simple HTTP Proxy ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <netdb.h>
#include <sys/socket.h>
#include <netinet/in.h>

#define PROXY_PORT 8080
#define MAX_BUF_SIZE 4096

// Parse the HTTP request and extract the target hostname and port
int parse_request(char *request, char **hostname, int *port) {
    char *host_start = strstr(request, "Host: ");
    if (!host_start) {
        return -1;
    }
    host_start += 6;
    char *host_end = strchr(host_start, '\n');
    if (!host_end) {
        return -1;
    }
    *hostname = malloc(host_end - host_start + 1);
    strncpy(*hostname, host_start, host_end - host_start);
    (*hostname)[host_end - host_start] = '\0';

    char *port_start = strstr(request, "Port: ");
    if (!port_start) {
        *port = 80;
    } else {
        port_start += 6;
        char *port_end = strchr(port_start, '\n');
        if (!port_end) {
            return -1;
        }
        char port_str[16];
        strncpy(port_str, port_start, port_end - port_start);
        port_str[port_end - port_start] = '\0';
        *port = atoi(port_str);
    }

    return 0;
}

// Connect to the target server
int connect_to_server(char *hostname, int port) {
    struct sockaddr_in server_addr;
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    struct hostent *server_host = gethostbyname(hostname);
    if (!server_host) {
        return -1;
    }
    server_addr.sin_addr = *((struct in_addr *)server_host->h_addr);
    server_addr.sin_port = htons(port);

    int server_sock = socket(AF_INET, SOCK_STREAM, 0);
    if (server_sock == -1) {
        return -1;
    }

    if (connect(server_sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1) {
        return -1;
    }

    return server_sock;
}

// Forward the request to the target server
int forward_request(int client_sock, int server_sock) {
    char buf[MAX_BUF_SIZE];
    int n;
    while ((n = read(client_sock, buf, MAX_BUF_SIZE)) > 0) {
        if (write(server_sock, buf, n) != n) {
            return -1;
        }
    }
    if (n == -1) {
        return -1;
    }
    return 0;
}

// Receive the response from the target server
int receive_response(int client_sock, int server_sock) {
    char buf[MAX_BUF_SIZE];
    int n;
    while ((n = read(server_sock, buf, MAX_BUF_SIZE)) > 0) {
        if (write(client_sock, buf, n) != n) {
            return -1;
        }
    }
    if (n == -1) {
        return -1;
    }
    return 0;
}

// Main entry point
int main(int argc, char *argv[]) {
    int proxy_sock = socket(AF_INET, SOCK_STREAM, 0);
    if (proxy_sock == -1) {
        perror("socket");
        exit(1);
    }

    struct sockaddr_in proxy_addr;
    memset(&proxy_addr, 0, sizeof(proxy_addr));
    proxy_addr.sin_family = AF_INET;
    proxy_addr.sin_addr.s_addr = htonl(INADDR_ANY);
    proxy_addr.sin_port = htons(PROXY_PORT);

    if (bind(proxy_sock, (struct sockaddr *)&proxy_addr, sizeof(proxy_addr)) == -1) {
        perror("bind");
        exit(1);
    }

    if (listen(proxy_sock, 5) == -1) {
        perror("listen");
        exit(1);
    }

    while (1) {
        struct sockaddr_in client_addr;
        socklen_t client_addr_len = sizeof(client_addr);
        int client_sock = accept(proxy_sock, (struct sockaddr *)&client_addr, &client_addr_len);
        if (client_sock == -1) {
            perror("accept");
            continue;
        }

        char request[MAX_BUF_SIZE];
        int n = read(client_sock, request, MAX_BUF_SIZE);
        if (n == -1) {
            perror("read");
            continue;
        }

        char *hostname;
        int port;
        if (parse_request(request, &hostname, &port) == -1) {
            write(client_sock, "HTTP/1.1 400 Bad Request\r\n\r\n", 27);
            continue;
        }

        int server_sock = connect_to_server(hostname, port);
        if (server_sock == -1) {
            write(client_sock, "HTTP/1.1 502 Bad Gateway\r\n\r\n", 30);
            continue;
        }

        if (forward_request(client_sock, server_sock) == -1) {
            perror("forward_request");
            continue;
        }

        if (receive_response(client_sock, server_sock) == -1) {
            perror("receive_response");
            continue;
        }

        close(server_sock);
        close(client_sock);
    }

    close(proxy_sock);

    return 0;
}