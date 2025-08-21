//Code Llama-13B DATASET v1.0 Category: TCP/IP Programming ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>

int main() {
    int sock, valread;
    struct sockaddr_in address;
    int opt = 1;
    int addrlen = sizeof(address);
    char buffer[1024] = {0};

    // Creating socket file descriptor
    if ((sock = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
        perror("socket failed");
        exit(1);
    }

    // Forcefully attaching socket to the port 8080
    if (setsockopt(sock, SOL_SOCKET, SO_REUSEADDR | SO_REUSEPORT, &opt, sizeof(opt))) {
        perror("setsockopt");
        exit(1);
    }

    address.sin_family = AF_INET;
    address.sin_addr.s_addr = INADDR_ANY;
    address.sin_port = htons(8080);

    // Forcefully attaching socket to the port 8080
    if (bind(sock, (struct sockaddr *)&address, sizeof(address)) < 0) {
        perror("bind failed");
        exit(1);
    }

    if (listen(sock, 3) < 0) {
        perror("listen");
        exit(1);
    }

    while (1) {
        valread = read(sock, buffer, 1024);
        printf("%s\n", buffer);

        // Do not write back to the client
        if (strstr(buffer, "GET / HTTP/1.1") != NULL) {
            printf("Request received\n");
            continue;
        }

        // Send response to the client
        if (write(sock, "HTTP/1.1 200 OK\n", 14) < 0) {
            perror("write");
            exit(1);
        }

        // Send response to the client
        if (write(sock, "Content-Type: text/html\n", 20) < 0) {
            perror("write");
            exit(1);
        }

        // Send response to the client
        if (write(sock, "Content-Length: 1024\n", 18) < 0) {
            perror("write");
            exit(1);
        }

        // Send response to the client
        if (write(sock, "\n", 1) < 0) {
            perror("write");
            exit(1);
        }

        // Send response to the client
        if (write(sock, "<html><body><h1>Hello World!</h1></body></html>\n", 44) < 0) {
            perror("write");
            exit(1);
        }
    }

    return 0;
}