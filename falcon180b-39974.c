//Falcon-180B DATASET v1.0 Category: Network Quality of Service (QoS) monitor ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <netinet/in.h>
#include <netinet/tcp.h>
#include <netdb.h>
#include <unistd.h>

#define BUFFER_SIZE 1024

int main(int argc, char **argv)
{
    int sockfd, n;
    struct sockaddr_in serv_addr;
    char send_data[BUFFER_SIZE];
    char recv_data[BUFFER_SIZE];

    // Create socket
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0)
    {
        printf("Error: Unable to create socket\n");
        exit(1);
    }

    // Set server address
    memset(&serv_addr, 0, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    inet_pton(AF_INET, "127.0.0.1", &serv_addr.sin_addr);
    serv_addr.sin_port = htons(8080);

    // Connect to server
    if (connect(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0)
    {
        printf("Error: Unable to connect to server\n");
        exit(1);
    }

    // Send request
    sprintf(send_data, "GET / HTTP/1.1\r\nHost: localhost\r\nConnection: close\r\n\r\n");
    send(sockfd, send_data, strlen(send_data), 0);

    // Read response
    n = recv(sockfd, recv_data, BUFFER_SIZE, 0);
    if (n < 0)
    {
        printf("Error: Unable to receive response\n");
        exit(1);
    }

    // Close socket
    close(sockfd);

    // Print response
    printf("Response:\n%s", recv_data);

    return 0;
}