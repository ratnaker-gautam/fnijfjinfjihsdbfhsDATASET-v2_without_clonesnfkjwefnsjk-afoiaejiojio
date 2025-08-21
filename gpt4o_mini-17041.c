//GPT-4o-mini DATASET v1.0 Category: Simple HTTP Proxy ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <netdb.h>

#define PORT 8080
#define BUFFER_SIZE 8192

void error(const char *msg) {
    perror(msg);
    exit(1);
}

void handle_client(int client_socket) {
    char buffer[BUFFER_SIZE];
    memset(buffer, 0, BUFFER_SIZE);
    int n = read(client_socket, buffer, BUFFER_SIZE - 1);
    
    if (n < 0) {
        error("Error reading from socket");
    }

    printf("Request: %s\n", buffer);

    // Extract host and port
    char *host_start = strstr(buffer, "Host: ");
    if (host_start == NULL) {
        fprintf(stderr, "Host header not found.\n");
        close(client_socket);
        return;
    }
    
    host_start += 6; // move past "Host: "
    char *host_end = strstr(host_start, "\r\n");
    if (host_end == NULL) {
        fprintf(stderr, "Invalid Host header.\n");
        close(client_socket);
        return;
    }
    
    *host_end = '\0'; // null-terminate the host string
    char *port_str = strstr(host_start, ":");
    char *hostname;

    if (port_str) {
        *port_str = '\0'; // split the host and port
        hostname = host_start;
        int port = atoi(port_str + 1);
        handle_request(hostname, port, buffer, n, client_socket);
    } else {
        hostname = host_start;
        handle_request(hostname, 80, buffer, n, client_socket);
    }
}

void handle_request(const char *hostname, int port, char *request, int request_len, int client_socket) {
    int server_socket;
    struct sockaddr_in server_addr;
    struct hostent *server;

    server_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (server_socket < 0) {
        error("Error opening socket");
    }

    server = gethostbyname(hostname);
    if (server == NULL) {
        fprintf(stderr, "No such host\n");
        close(client_socket);
        return;
    }

    memset((char *) &server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    bcopy((char *)server->h_addr, (char *)&server_addr.sin_addr.s_addr, server->h_length);
    server_addr.sin_port = htons(port);

    if (connect(server_socket, (struct sockaddr *) &server_addr, sizeof(server_addr)) < 0) {
        error("Error connecting to server");
    }

    // Send request to the server
    write(server_socket, request, request_len);

    // Read response from server
    char response[BUFFER_SIZE];
    memset(response, 0, BUFFER_SIZE);
    int bytes_read;

    while ((bytes_read = read(server_socket, response, BUFFER_SIZE - 1)) > 0) {
        write(client_socket, response, bytes_read);
        memset(response, 0, BUFFER_SIZE);
    }

    close(server_socket);
    close(client_socket);
}

int main() {
    int listen_socket, client_socket;
    struct sockaddr_in serv_addr, cli_addr;
    socklen_t clilen;

    listen_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (listen_socket < 0) {
        error("Error opening listen socket");
    }

    memset((char *) &serv_addr, 0, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = INADDR_ANY;
    serv_addr.sin_port = htons(PORT);

    if (bind(listen_socket, (struct sockaddr *) &serv_addr, sizeof(serv_addr)) < 0) {
        error("Error on binding");
    }

    listen(listen_socket, 5);
    clilen = sizeof(cli_addr);

    printf("Simple HTTP Proxy running on port %d\n", PORT);
    
    while (1) {
        client_socket = accept(listen_socket, (struct sockaddr *) &cli_addr, &clilen);
        if (client_socket < 0) {
            error("Error on accept");
        }

        if (fork() == 0) {
            close(listen_socket);
            handle_client(client_socket);
            exit(0);
        }
        close(client_socket);
    }
    
    close(listen_socket);
    return 0;
}