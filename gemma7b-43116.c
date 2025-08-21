//Gemma-7B DATASET v1.0 Category: Building a HTTP Client ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <sys/stat.h>
#include <netdb.h>

#define MAX_BUFFER_SIZE 1024

typedef struct Client {
    char *hostname;
    int port;
    char *username;
    char *password;
} Client;

int main() {
    Client client;

    client.hostname = "localhost";
    client.port = 8080;
    client.username = "john.doe";
    client.password = "secret";

    // Connect to the server
    int sockfd = socket(AF_INET, SOCK_STREAM, htons(8080));
    struct sockaddr_in servaddr;
    memset(&servaddr, 0, sizeof(servaddr));
    servaddr.sin_family = AF_INET;
    servaddr.sin_port = htons(client.port);
    servaddr.sin_addr.s_addr = inet_addr(client.hostname);
    connect(sockfd, (struct sockaddr *)&servaddr, sizeof(servaddr));

    // Send credentials
    char message[MAX_BUFFER_SIZE];
    sprintf(message, "USERNAME: %s\nPASSWORD: %s", client.username, client.password);
    write(sockfd, message, strlen(message));

    // Receive response
    read(sockfd, message, MAX_BUFFER_SIZE);

    // Print response
    printf("%s", message);

    // Close connection
    close(sockfd);

    return 0;
}