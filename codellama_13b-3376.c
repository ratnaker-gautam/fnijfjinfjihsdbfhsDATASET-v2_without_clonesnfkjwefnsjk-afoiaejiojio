//Code Llama-13B DATASET v1.0 Category: Simple Web Server ; Style: excited
/*
 * Simple Web Server in C
 * By: Your Name
 *
 * This is a simple web server that listens on port 80 and responds to
 * GET requests with a simple HTML page.
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 80
#define BUF_SIZE 1024

void error_handling(const char *msg)
{
    fprintf(stderr, "%s", msg);
    exit(1);
}

int main(int argc, char *argv[])
{
    int sock;
    int client_sock;
    struct sockaddr_in server_addr, client_addr;
    socklen_t client_len = sizeof(client_addr);
    char message[BUF_SIZE];
    char buffer[BUF_SIZE];

    // Create socket
    sock = socket(PF_INET, SOCK_STREAM, 0);
    if (sock == -1) {
        error_handling("socket() error");
    }

    // Set server address
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = htonl(INADDR_ANY);
    server_addr.sin_port = htons(PORT);

    // Bind socket
    if (bind(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1) {
        error_handling("bind() error");
    }

    // Listen socket
    if (listen(sock, 5) == -1) {
        error_handling("listen() error");
    }

    while (1) {
        // Accept client
        client_sock = accept(sock, (struct sockaddr *)&client_addr, &client_len);
        if (client_sock == -1) {
            error_handling("accept() error");
        }

        // Read client message
        memset(message, 0, BUF_SIZE);
        if (read(client_sock, message, BUF_SIZE) == -1) {
            error_handling("read() error");
        }

        // Send response
        char response[] = "<html><body><h1>Hello, World!</h1></body></html>";
        write(client_sock, response, sizeof(response));

        // Close client socket
        close(client_sock);
    }

    return 0;
}