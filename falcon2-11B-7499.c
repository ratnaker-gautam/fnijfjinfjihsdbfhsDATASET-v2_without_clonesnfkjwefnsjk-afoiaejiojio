//Falcon2-11B DATASET v1.0 Category: Intrusion detection system ; Style: genius
#include<stdio.h>
#include<sys/types.h>
#include<sys/socket.h>
#include<netinet/in.h>
#include<string.h>
#include<arpa/inet.h>
#include<netdb.h>
#include<unistd.h>
#include<stdlib.h>

// Global Variables
int sockfd, n;
struct sockaddr_in server, client;
char buffer[1024];

// Function Prototype
void error(const char *msg);
void connect_to_server();
void receive_data();
void send_data();
void close_connection();

int main()
{
    // Create a socket
    if ((sockfd = socket(AF_INET, SOCK_STREAM, 0)) < 0)
    {
        perror("socket failed");
        exit(EXIT_FAILURE);
    }

    // Store the server's address and port number
    server.sin_family = AF_INET;
    server.sin_port = htons(8080);
    server.sin_addr.s_addr = inet_addr("127.0.0.1");

    // Connect to the server
    connect_to_server();

    // Receive data from the server
    receive_data();

    // Send data to the server
    send_data();

    // Close the connection
    close_connection();

    return 0;
}

void connect_to_server()
{
    // Connect to the server
    if (connect(sockfd, (struct sockaddr *)&server, sizeof(server)) < 0)
    {
        perror("connect failed");
        exit(EXIT_FAILURE);
    }
}

void receive_data()
{
    // Receive data from the server
    n = recv(sockfd, buffer, 1024, 0);
    if (n < 0)
    {
        perror("recv failed");
        exit(EXIT_FAILURE);
    }

    // Print the received data
    printf("Received data: %s\n", buffer);
}

void send_data()
{
    // Send data to the server
    strcpy(buffer, "Hello, server!");
    if (send(sockfd, buffer, strlen(buffer), 0) < 0)
    {
        perror("send failed");
        exit(EXIT_FAILURE);
    }

    // Print the sent data
    printf("Sent data: %s\n", buffer);
}

void close_connection()
{
    // Close the connection
    if (close(sockfd) < 0)
    {
        perror("close failed");
        exit(EXIT_FAILURE);
    }
}

void error(const char *msg)
{
    perror(msg);
    exit(EXIT_FAILURE);
}