//Code Llama-13B DATASET v1.0 Category: Chat server ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>

#define PORT 8080
#define MAX_CLIENTS 5
#define MAX_MSG_LEN 256

int main(int argc, char *argv[]) {
    int sock, new_sock, client_len, n;
    struct sockaddr_in server, client;
    char message[MAX_MSG_LEN];
    char *hello = "Hello, client!";
    char *goodbye = "Goodbye!";

    // create a socket
    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("socket");
        exit(1);
    }

    // set up address of server
    server.sin_family = AF_INET;
    server.sin_addr.s_addr = INADDR_ANY;
    server.sin_port = htons(PORT);

    // bind the socket to the address
    if (bind(sock, (struct sockaddr *)&server, sizeof(server)) < 0) {
        perror("bind");
        exit(1);
    }

    // listen for incoming connections
    if (listen(sock, MAX_CLIENTS) < 0) {
        perror("listen");
        exit(1);
    }

    // accept incoming connections
    client_len = sizeof(client);
    new_sock = accept(sock, (struct sockaddr *)&client, &client_len);
    if (new_sock < 0) {
        perror("accept");
        exit(1);
    }

    // send a message to the client
    n = send(new_sock, hello, strlen(hello), 0);
    if (n < 0) {
        perror("send");
        exit(1);
    }

    // receive a message from the client
    n = recv(new_sock, message, MAX_MSG_LEN, 0);
    if (n < 0) {
        perror("recv");
        exit(1);
    }
    printf("Received message: %s\n", message);

    // send a goodbye message
    n = send(new_sock, goodbye, strlen(goodbye), 0);
    if (n < 0) {
        perror("send");
        exit(1);
    }

    // close the socket
    close(new_sock);
    close(sock);

    return 0;
}