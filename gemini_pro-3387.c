//GEMINI-pro DATASET v1.0 Category: TCP/IP Programming ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>

int main()
{
    // Create a socket
    int sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock == -1)
    {
        perror("socket");
        return EXIT_FAILURE;
    }

    // Bind the socket to an address
    struct sockaddr_in addr;
    memset(&addr, 0, sizeof(addr));
    addr.sin_family = AF_INET;
    addr.sin_port = htons(80);
    addr.sin_addr.s_addr = htonl(INADDR_ANY);
    if (bind(sock, (struct sockaddr *)&addr, sizeof(addr)) == -1)
    {
        perror("bind");
        return EXIT_FAILURE;
    }

    // Listen for connections
    if (listen(sock, 5) == -1)
    {
        perror("listen");
        return EXIT_FAILURE;
    }

    // Accept a connection
    struct sockaddr_in client_addr;
    socklen_t client_addr_len = sizeof(client_addr);
    int client_sock = accept(sock, (struct sockaddr *)&client_addr, &client_addr_len);
    if (client_sock == -1)
    {
        perror("accept");
        return EXIT_FAILURE;
    }

    // Read the request
    char buf[1024];
    int n = read(client_sock, buf, sizeof(buf));
    if (n == -1)
    {
        perror("read");
        return EXIT_FAILURE;
    }

    // Parse the request
    char *method = strtok(buf, " ");
    char *path = strtok(NULL, " ");
    char *version = strtok(NULL, "\r\n");

    // Create the response
    char response[2048];
    sprintf(response, "HTTP/1.1 200 OK\r\nContent-Type: text/html\r\n\r\n<h1>Thank you for your request!</h1>");

    // Send the response
    n = write(client_sock, response, strlen(response));
    if (n == -1)
    {
        perror("write");
        return EXIT_FAILURE;
    }

    // Close the connection
    close(client_sock);
    close(sock);

    return EXIT_SUCCESS;
}