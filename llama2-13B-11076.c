//LLAMA2-13B DATASET v1.0 Category: Database querying ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 8080

int main(int argc, char *argv[]) {
    int sock;
    struct sockaddr_in server_addr;
    char query[1024];
    char response[1024];
    int bytes_sent, bytes_received;

    // Create a socket
    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("Socket creation failed");
        exit(1);
    }

    // Set up the server address
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(PORT);
    inet_pton(AF_INET, "127.0.0.1", &server_addr.sin_addr);

    // Connect to the server
    if (connect(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("Connection failed");
        exit(1);
    }

    // Form the query
    sprintf(query, "SELECT * FROM employees WHERE salary > %d", 50000);

    // Send the query to the server
    bytes_sent = send(sock, query, strlen(query), 0);
    if (bytes_sent < 0) {
        perror("Query sending failed");
        exit(1);
    }

    // Receive the response from the server
    bytes_received = recv(sock, response, 1024, 0);
    if (bytes_received < 0) {
        perror("Query receiving failed");
        exit(1);
    }

    // Print the response
    printf("%s", response);

    // Close the socket
    close(sock);

    return 0;
}