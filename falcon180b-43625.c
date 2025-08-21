//Falcon-180B DATASET v1.0 Category: Client Server Application ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>

#define BUFFER_SIZE 1024

// server address
struct sockaddr_in server_addr;

// socket descriptor
int sock;

// function to print error message and exit program
void error(char *msg)
{
    perror(msg);
    exit(1);
}

// function to send message to server
int send_message(int sock, char *message)
{
    int bytes_sent;
    bytes_sent = send(sock, message, strlen(message), 0);
    if (bytes_sent < 0)
    {
        error("Error sending message");
    }
    return bytes_sent;
}

// function to receive message from server
int receive_message(int sock, char *buffer)
{
    int bytes_received;
    bytes_received = recv(sock, buffer, BUFFER_SIZE, 0);
    if (bytes_received < 0)
    {
        error("Error receiving message");
    }
    return bytes_received;
}

// function to handle server response
void handle_response(char *response)
{
    printf("Server response: %s\n", response);
}

// function to connect to server
int connect_to_server()
{
    int ret;
    ret = inet_pton(AF_INET, "127.0.0.1", &server_addr.sin_addr);
    if (ret == 0)
    {
        error("Invalid server address");
    }
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(12345);
    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0)
    {
        error("Error creating socket");
    }
    ret = connect(sock, (struct sockaddr *)&server_addr, sizeof(server_addr));
    if (ret < 0)
    {
        error("Error connecting to server");
    }
    return ret;
}

// main function
int main()
{
    char message[BUFFER_SIZE];
    char response[BUFFER_SIZE];
    int bytes_received;

    // connect to server
    connect_to_server();

    // send message to server
    printf("Enter message to send: ");
    fgets(message, BUFFER_SIZE, stdin);
    send_message(sock, message);

    // receive message from server
    bytes_received = receive_message(sock, response);

    // handle server response
    handle_response(response);

    // close socket
    close(sock);

    return 0;
}