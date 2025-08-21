//Code Llama-13B DATASET v1.0 Category: Networking ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

int main() {
    int sock, client_sock;
    struct sockaddr_in server, client;
    char buffer[1024];
    socklen_t len;

    // create socket
    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock == -1) {
        perror("socket creation failed");
        exit(1);
    }

    // specify address and port
    server.sin_family = AF_INET;
    server.sin_addr.s_addr = INADDR_ANY;
    server.sin_port = htons(8080);

    // bind socket to address and port
    if (bind(sock, (struct sockaddr *)&server, sizeof(server)) == -1) {
        perror("bind failed");
        exit(1);
    }

    // listen for incoming connections
    if (listen(sock, 3) == -1) {
        perror("listen failed");
        exit(1);
    }

    printf("Server waiting for incoming connections...\n");

    // accept incoming connections
    client_sock = accept(sock, (struct sockaddr *)&client, &len);
    if (client_sock == -1) {
        perror("accept failed");
        exit(1);
    }

    printf("Connection accepted from %s:%d\n", inet_ntoa(client.sin_addr), ntohs(client.sin_port));

    // receive data from client
    recv(client_sock, buffer, 1024, 0);
    printf("Received: %s\n", buffer);

    // send data to client
    send(client_sock, "Hello from server!", 15, 0);

    // close connection
    close(client_sock);
    close(sock);

    return 0;
}