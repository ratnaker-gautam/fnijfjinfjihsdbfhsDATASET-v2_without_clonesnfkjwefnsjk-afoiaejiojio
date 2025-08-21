//Code Llama-13B DATASET v1.0 Category: Building a IMAP Client ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>
 
#define PORT 143
 
int main(int argc, char *argv[])
{
    // create a socket
    int sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0)
    {
        perror("Failed to create socket");
        return -1;
    }
 
    // connect to the IMAP server
    struct sockaddr_in server_addr;
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(PORT);
    server_addr.sin_addr.s_addr = inet_addr("127.0.0.1");
    if (connect(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0)
    {
        perror("Failed to connect to server");
        return -1;
    }
 
    // send the login command
    char cmd[] = "LOGIN username password\r\n";
    send(sock, cmd, strlen(cmd), 0);
 
    // receive the server response
    char buffer[1024];
    int bytes = recv(sock, buffer, sizeof(buffer), 0);
    if (bytes < 0)
    {
        perror("Failed to receive response");
        return -1;
    }
 
    // print the server response
    printf("Server response: %s\n", buffer);
 
    // close the socket
    close(sock);
 
    return 0;
}