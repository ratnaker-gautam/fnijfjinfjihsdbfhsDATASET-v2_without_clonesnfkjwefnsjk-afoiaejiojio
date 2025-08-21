//Code Llama-13B DATASET v1.0 Category: Client Server Application ; Style: expert-level
// Client Server Application Example Program

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>

// Function to create a socket
int create_socket(int type, int protocol)
{
    int sock = socket(AF_INET, type, protocol);
    if (sock < 0)
    {
        perror("socket() failed");
        return -1;
    }
    return sock;
}

// Function to bind a socket to a port
int bind_socket(int sock, const char *ip, int port)
{
    struct sockaddr_in addr;
    addr.sin_family = AF_INET;
    addr.sin_port = htons(port);
    addr.sin_addr.s_addr = inet_addr(ip);
    if (bind(sock, (struct sockaddr *)&addr, sizeof(addr)) < 0)
    {
        perror("bind() failed");
        return -1;
    }
    return 0;
}

// Function to connect to a server
int connect_socket(int sock, const char *ip, int port)
{
    struct sockaddr_in addr;
    addr.sin_family = AF_INET;
    addr.sin_port = htons(port);
    addr.sin_addr.s_addr = inet_addr(ip);
    if (connect(sock, (struct sockaddr *)&addr, sizeof(addr)) < 0)
    {
        perror("connect() failed");
        return -1;
    }
    return 0;
}

// Function to send data over a socket
int send_data(int sock, const char *data, int length)
{
    int bytes_sent = send(sock, data, length, 0);
    if (bytes_sent < 0)
    {
        perror("send() failed");
        return -1;
    }
    return bytes_sent;
}

// Function to receive data over a socket
int receive_data(int sock, char *data, int length)
{
    int bytes_received = recv(sock, data, length, 0);
    if (bytes_received < 0)
    {
        perror("recv() failed");
        return -1;
    }
    return bytes_received;
}

// Function to close a socket
int close_socket(int sock)
{
    if (close(sock) < 0)
    {
        perror("close() failed");
        return -1;
    }
    return 0;
}

int main()
{
    int client_sock = create_socket(SOCK_STREAM, 0);
    if (client_sock < 0)
    {
        return 1;
    }

    // Bind the client socket to a port
    bind_socket(client_sock, "127.0.0.1", 5000);

    // Connect to the server socket
    connect_socket(client_sock, "127.0.0.1", 5001);

    // Send some data to the server
    char *message = "Hello, server!";
    send_data(client_sock, message, strlen(message));

    // Receive some data from the server
    char buffer[1024];
    receive_data(client_sock, buffer, 1024);
    printf("Received from server: %s\n", buffer);

    // Close the client socket
    close_socket(client_sock);

    return 0;
}