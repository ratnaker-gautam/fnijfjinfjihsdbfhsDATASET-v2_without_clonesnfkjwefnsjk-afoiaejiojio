//Falcon2-11B DATASET v1.0 Category: Network Packet Monitoring ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <netinet/in.h>
#include <netinet/tcp.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <netdb.h>

#define BUF_SIZE 1024

int main() {
    int sockfd, portno;
    struct sockaddr_in server_addr;
    char buf[BUF_SIZE];

    // create a socket
    if ((sockfd = socket(AF_INET, SOCK_STREAM, 0)) == -1) {
        perror("ERROR opening socket");
        exit(1);
    }

    // set up server address struct
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(5000);
    server_addr.sin_addr.s_addr = INADDR_ANY;

    // bind to the port
    if (bind(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1) {
        perror("ERROR on binding");
        exit(1);
    }

    // listen for incoming connections
    if (listen(sockfd, 5) == -1) {
        perror("ERROR on listening");
        exit(1);
    }

    // accept a connection
    struct sockaddr_in client_addr;
    socklen_t client_len = sizeof(client_addr);
    int clientfd = accept(sockfd, (struct sockaddr *)&client_addr, &client_len);

    if (clientfd == -1) {
        perror("ERROR on accepting");
        exit(1);
    }

    // receive data from client
    printf("Received data: %s\n", buf);

    // close socket
    close(sockfd);
    return 0;
}