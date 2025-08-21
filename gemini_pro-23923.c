//GEMINI-pro DATASET v1.0 Category: Networking ; Style: rigorous
#include <stdio.h>     // for printf
#include <stdlib.h>    // for exit

#include <sys/socket.h> // for socket(), bind(), listen(), accept()
#include <netinet/in.h> // for sockaddr_in
#include <arpa/inet.h>  // for inet_addr()
#include <unistd.h>     // for close()

#define PORT 8080

// Error handling function
void error(char *msg) {
    perror(msg);
    exit(1);
}

int main() {
    int server_fd, new_socket, valread;
    struct sockaddr_in address;
    int addrlen = sizeof(address);

    // Creating a socket
    if ((server_fd = socket(AF_INET, SOCK_STREAM, 0)) == 0) {
        error("socket failed");
    }

    // Setting the socket options
    int opt = 1;
    if (setsockopt(server_fd, SOL_SOCKET, SO_REUSEADDR | SO_REUSEPORT, &opt, sizeof(opt))) {
        error("setsockopt failed");
    }

    // Initializing the address structure
    address.sin_family = AF_INET;
    address.sin_addr.s_addr = INADDR_ANY;
    address.sin_port = htons(PORT);

    // Binding the socket to the address
    if (bind(server_fd, (struct sockaddr *)&address, sizeof(address)) < 0) {
        error("bind failed");
    }

    // Listening for client connections
    if (listen(server_fd, 3) < 0) {
        error("listen failed");
    }

    printf("Server listening on port %d\n", PORT);

    while (1) {
        // Accepting a client connection
        if ((new_socket = accept(server_fd, (struct sockaddr *)&address, (socklen_t *)&addrlen)) < 0) {
            error("accept failed");
        }

        printf("New connection from %s\n", inet_ntoa(address.sin_addr));

        char buffer[1024] = {0};
        valread = read(new_socket, buffer, sizeof(buffer));

        printf("Client sent: %s\n", buffer);

        char *response = "Hello from the server!";
        send(new_socket, response, strlen(response), 0);

        close(new_socket);
    }

    return 0;
}