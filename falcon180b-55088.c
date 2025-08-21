//Falcon-180B DATASET v1.0 Category: Wireless Network Scanner ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <netdb.h>

#define BUFFERSIZE 1024

int main(int argc, char *argv[])
{
    int sd, ret;
    struct sockaddr_in server_addr;
    struct hostent *host_info;
    char buffer[BUFFERSIZE];
    char *ip_address;

    // Check if the correct number of arguments are provided
    if (argc!= 2)
    {
        printf("Usage:./program <IP Address>\n");
        return 1;
    }

    // Convert the IP address string to a numerical format
    ip_address = argv[1];
    inet_pton(AF_INET, ip_address, &server_addr.sin_addr);

    // Initialize the socket
    sd = socket(AF_INET, SOCK_STREAM, 0);
    if (sd == -1)
    {
        printf("Error creating socket\n");
        return 1;
    }

    // Set the server address
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(80);

    // Connect to the server
    ret = connect(sd, (struct sockaddr *)&server_addr, sizeof(server_addr));
    if (ret == -1)
    {
        printf("Error connecting to server\n");
        return 1;
    }

    // Send a GET request to the server
    sprintf(buffer, "GET / HTTP/1.1\r\nHost: %s\r\n\r\n", ip_address);
    send(sd, buffer, strlen(buffer), 0);

    // Receive the response from the server
    ret = recv(sd, buffer, BUFFERSIZE, 0);
    if (ret == -1)
    {
        printf("Error receiving response\n");
        return 1;
    }

    // Print the response
    printf("Response:\n%s\n", buffer);

    // Close the socket
    close(sd);

    return 0;
}