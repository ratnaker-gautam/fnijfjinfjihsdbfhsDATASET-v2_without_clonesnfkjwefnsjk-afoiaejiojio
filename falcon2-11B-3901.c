//Falcon2-11B DATASET v1.0 Category: Smart home light control ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <netdb.h>
#include <string.h>
#include <arpa/inet.h>

int main(int argc, char *argv[])
{
    // Define the IP address and port number of the server
    const char* IP = "192.168.1.100";
    const int PORT = 8080;

    // Create a socket for TCP communication
    int sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd == -1) {
        perror("Error creating socket");
        return 1;
    }

    // Set the socket options
    int on = 1;
    setsockopt(sockfd, SOL_SOCKET, SO_REUSEADDR, &on, sizeof(int));

    // Set the server address and port number
    struct sockaddr_in serv_addr;
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_port = htons(PORT);
    serv_addr.sin_addr.s_addr = inet_addr(IP);

    // Connect to the server
    if (connect(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
        perror("Error connecting to server");
        return 1;
    }

    // Send a message to the server to turn on the lights
    char message[100] = "ON";
    send(sockfd, message, strlen(message), 0);

    // Receive a response from the server
    char response[100];
    int n = recv(sockfd, response, 100, 0);
    if (n < 0) {
        perror("Error receiving response");
        return 1;
    }

    // Print the response from the server
    printf("Server response: %s\n", response);

    // Close the socket
    close(sockfd);

    return 0;
}