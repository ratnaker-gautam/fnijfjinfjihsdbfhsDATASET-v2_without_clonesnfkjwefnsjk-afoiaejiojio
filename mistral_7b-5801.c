//MISTRAL-7B DATASET v1.0 Category: Firewall ; Style: peaceful
#include <arpa/inet.h>
#include <netinet/ip.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <unistd.h>

#define PORT 8080
#define MAX_BUFFER 1024

void print_ip(char *ip) {
    char ipstr[INET_ADDRSTRLEN];
    inet_ntop(AF_INET, &((struct sockaddr_in *)ip)->sin_addr, ipstr, INET_ADDRSTRLEN);
    printf("IP Address: %s\n", ipstr);
}

int main() {
    int server_fd, new_socket, valread;
    struct sockaddr_in address;
    int opt = 1;
    int addrlen = sizeof(address);
    char buffer[MAX_BUFFER] = {0};
    char *hello = "Welcome to our peaceful firewall!\n";

    // Create socket file descriptor
    if ((server_fd = socket(AF_INET, SOCK_STREAM, 0)) == 0) {
        perror("socket failed");
        exit(EXIT_FAILURE);
    }

    // Attach socket to the specified port
    address.sin_family = AF_INET;
    address.sin_addr.s_addr = INADDR_ANY;
    address.sin_port = htons(PORT);
    if (bind(server_fd, (struct sockaddr *)&address, sizeof(address)) < 0) {
        perror("bind failed");
        exit(EXIT_FAILURE);
    }

    // Listen for incoming connections
    listen(server_fd, 3);

    printf("Listening on port %d\n", PORT);

    while (1) {
        // Accept new connection
        if ((new_socket = accept(server_fd, (struct sockaddr *)&address, (socklen_t *)&addrlen)) < 0) {
            perror("accept");
            exit(EXIT_FAILURE);
        }

        print_ip(&address.sin_addr);

        // Send welcome message
        send(new_socket, hello, strlen(hello), 0);

        // Read data from client
        valread = read(new_socket, buffer, MAX_BUFFER);
        printf("Client message: %s\n", buffer);

        // Process the data and decide whether to allow or deny access
        if (strstr(buffer, "peaceful") != NULL) {
            printf("Access granted\n");
            send(new_socket, "Access granted\n", strlen("Access granted\n"), 0);
        } else {
            printf("Access denied\n");
            send(new_socket, "Access denied\n", strlen("Access denied\n"), 0);
            close(new_socket);
        }
    }

    return 0;
}