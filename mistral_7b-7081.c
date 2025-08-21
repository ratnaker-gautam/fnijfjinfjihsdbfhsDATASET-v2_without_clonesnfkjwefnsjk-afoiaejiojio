//MISTRAL-7B DATASET v1.0 Category: TCP/IP Programming ; Style: single-threaded
#include <arpa/inet.h>
#include <netinet/in.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <unistd.h>

#define PORT 54000
#define BUFFER_SIZE 1024

void die(const char *msg) {
    perror(msg);
    exit(1);
}

int main() {
    int server_fd, new_socket, valread;
    struct sockaddr_in address;
    int opt = 1;
    int addrlen = sizeof(address);
    char buffer[BUFFER_SIZE] = {0};

    // Creating socket file descriptor
    if ((server_fd = socket(AF_INET, SOCK_STREAM, 0)) == 0)
        die("socket failed");

    // Forcefully attaching socket to the port 54000
    if (setsockopt(server_fd, SOL_SOCKET, SO_REUSEADDR | SO_REUSEPORT, &opt,
                   sizeof(opt)))
        die("setsockopt");
    address.sin_family = AF_INET;
    address.sin_addr.s_addr = INADDR_ANY;
    address.sin_port = htons(PORT);

    // Forcefully attaching socket to the port 54000
    if (bind(server_fd, (struct sockaddr *)&address, sizeof(address)) < 0)
        die("bind failed");
    if (listen(server_fd, 3) < 0)
        die("listen");

    printf("Server listening on port %d\n", PORT);

    while (true) {
        // Accepting an incoming connection
        if ((new_socket = accept(server_fd, (struct sockaddr *)&address,
                                 (socklen_t *)&addrlen)) < 0)
            die("accept");

        // Receiving data from client
        valread = read(new_socket, buffer, BUFFER_SIZE);
        if (valread == 0) {
            // No more data was read, so connection has been closed by the client
            printf("Client disconnected\n");
            close(new_socket);
            continue;
        }

        // Sending data back to the client
        send(new_socket, "Hello, Client!\n", strlen("Hello, Client!\n"), 0);
        printf("Message sent to client: %s\n", buffer);

        close(new_socket);
    }

    return 0;
}