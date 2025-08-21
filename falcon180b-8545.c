//Falcon-180B DATASET v1.0 Category: Networking ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <math.h>

int main() {
    int listen_fd, conn_fd, addrlen, new_socket, valread, sd;
    char buffer[1024];
    struct sockaddr_in serv_addr, cli_addr;
    double x, y;
    char *ptr;

    // Create socket
    listen_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (listen_fd == 0) {
        perror("socket failed");
        exit(EXIT_FAILURE);
    }

    puts("Socket created");

    // Set socket option
    int opt = 1;
    setsockopt(listen_fd, SOL_SOCKET, SO_REUSEADDR, (char *)&opt, sizeof(opt));

    // Set address structure
    memset(&serv_addr, '0', sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = INADDR_ANY;
    serv_addr.sin_port = htons(8080);

    // Bind
    if (bind(listen_fd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
        perror("bind failed");
        exit(EXIT_FAILURE);
    }

    puts("Bind complete");

    // Listen
    if (listen(listen_fd, 5) < 0) {
        perror("listen");
        exit(EXIT_FAILURE);
    }

    puts("Now the server is listening...");

    // Accept and receive data from client
    addrlen = sizeof(cli_addr);
    conn_fd = accept(listen_fd, (struct sockaddr *)&cli_addr, &addrlen);
    if (conn_fd < 0) {
        perror("accept");
        exit(EXIT_FAILURE);
    }

    puts("Connection accepted");

    while (1) {
        bzero(buffer, 1024);
        valread = read(conn_fd, buffer, 1024);
        if (valread <= 0) {
            perror("read");
            exit(EXIT_FAILURE);
        }
        buffer[valread] = '\0';
        printf("Received string is %s\n", buffer);

        // Convert string to double
        x = strtod(buffer, &ptr);
        y = strtod(ptr, NULL);

        // Perform mathematical operation
        double result = pow(x, y);

        // Send result back to client
        sprintf(buffer, "%.2f^%.2f = %.2f", x, y, result);
        write(conn_fd, buffer, strlen(buffer));
        bzero(buffer, 1024);
    }

    close(conn_fd);
    close(listen_fd);
    return 0;
}