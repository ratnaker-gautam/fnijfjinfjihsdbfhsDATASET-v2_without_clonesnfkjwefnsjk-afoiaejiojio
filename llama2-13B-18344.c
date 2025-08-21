//LLAMA2-13B DATASET v1.0 Category: Networking ; Style: recursive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 8080

void recv_message(int sock);
void send_message(int sock, char *message);
void connect_to_server(int sock);

int main(void)
{
    int sock;
    struct sockaddr_in server_addr;

    // Create a socket
    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("Socket creation failed");
        exit(EXIT_FAILURE);
    }

    // Set up the server address
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(PORT);
    inet_pton(AF_INET, "127.0.0.1", &server_addr.sin_addr);

    // Connect to the server
    connect_to_server(sock);

    // Recursively send and receive messages
    recv_message(sock);

    return 0;
}

void recv_message(int sock)
{
    char buffer[1024];
    int len = recv(sock, buffer, 1024, 0);
    if (len < 0) {
        perror("Recv failed");
        exit(EXIT_FAILURE);
    }

    printf("Received message: %s\n", buffer);

    // Recursively call recv_message to receive more messages
    recv_message(sock);
}

void send_message(int sock, char *message)
{
    int len = send(sock, message, strlen(message), 0);
    if (len < 0) {
        perror("Send failed");
        exit(EXIT_FAILURE);
    }

    printf("Sent message: %s\n", message);
}

void connect_to_server(int sock)
{
    struct sockaddr_in server_addr;
    int len = connect(sock, (struct sockaddr *)&server_addr, sizeof(server_addr));
    if (len < 0) {
        perror("Connect failed");
        exit(EXIT_FAILURE);
    }

    printf("Connected to server\n");
}