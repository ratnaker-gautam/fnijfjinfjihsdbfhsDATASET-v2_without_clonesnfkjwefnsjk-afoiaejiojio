//GEMINI-pro DATASET v1.0 Category: Client Server Application ; Style: enthusiastic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>

int main()
{
    // Create a socket.
    int sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0)
    {
        perror("socket");
        exit(1);
    }

    // Bind the socket to an address.
    struct sockaddr_in addr;
    memset(&addr, 0, sizeof(addr));
    addr.sin_family = AF_INET;
    addr.sin_port = htons(8080);
    addr.sin_addr.s_addr = inet_addr("127.0.0.1");
    if (bind(sock, (struct sockaddr *)&addr, sizeof(addr)) < 0)
    {
        perror("bind");
        exit(1);
    }

    // Listen for incoming connections.
    if (listen(sock, 5) < 0)
    {
        perror("listen");
        exit(1);
    }

    // Accept an incoming connection.
    int client_sock = accept(sock, NULL, NULL);
    if (client_sock < 0)
    {
        perror("accept");
        exit(1);
    }

    // Read data from the client.
    char buf[1024];
    memset(buf, 0, sizeof(buf));
    int bytes_read = read(client_sock, buf, sizeof(buf));
    if (bytes_read < 0)
    {
        perror("read");
        exit(1);
    }

    // Process the data.
    printf("Received data: %s\n", buf);

    // Write data to the client.
    char *response = "Hello from the server!";
    int bytes_written = write(client_sock, response, strlen(response));
    if (bytes_written < 0)
    {
        perror("write");
        exit(1);
    }

    // Close the client socket.
    close(client_sock);

    // Close the server socket.
    close(sock);

    return 0;
}