//Code Llama-13B DATASET v1.0 Category: Intrusion detection system ; Style: inquisitive
#include <stdio.h>
    #include <stdlib.h>
    #include <string.h>
    #include <unistd.h>
    #include <sys/types.h>
    #include <sys/socket.h>
    #include <netinet/in.h>
    #include <arpa/inet.h>

    #define PORT 8080
    #define MAX_CLIENTS 10

    int main(int argc, char *argv[]) {
        int server_fd, client_fd;
        struct sockaddr_in server_addr, client_addr;
        socklen_t client_len = sizeof(client_addr);
        char buffer[1024];
        int bytes_read;
        char *client_ip;

        // Create a socket
        server_fd = socket(AF_INET, SOCK_STREAM, 0);
        if (server_fd == 0) {
            perror("socket failed");
            exit(EXIT_FAILURE);
        }

        // Set address and port
        server_addr.sin_family = AF_INET;
        server_addr.sin_addr.s_addr = INADDR_ANY;
        server_addr.sin_port = htons(PORT);

        // Bind and listen
        if (bind(server_fd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
            perror("bind failed");
            exit(EXIT_FAILURE);
        }
        if (listen(server_fd, MAX_CLIENTS) < 0) {
            perror("listen failed");
            exit(EXIT_FAILURE);
        }

        // Accept connections
        while (1) {
            client_fd = accept(server_fd, (struct sockaddr *)&client_addr, &client_len);
            if (client_fd < 0) {
                perror("accept failed");
                exit(EXIT_FAILURE);
            }

            // Get client's IP address
            client_ip = inet_ntoa(client_addr.sin_addr);
            printf("Client connected with IP: %s\n", client_ip);

            // Read data from client
            bytes_read = read(client_fd, buffer, sizeof(buffer));
            if (bytes_read < 0) {
                perror("read failed");
                exit(EXIT_FAILURE);
            }
            printf("Client sent: %s\n", buffer);

            // Check if data contains suspicious activity
            if (strstr(buffer, "DROP TABLE") != NULL || strstr(buffer, "DROP DATABASE") != NULL) {
                printf("Suspicious activity detected from client with IP: %s\n", client_ip);
            }

            // Send response to client
            strcpy(buffer, "ACK");
            if (write(client_fd, buffer, sizeof(buffer)) < 0) {
                perror("write failed");
                exit(EXIT_FAILURE);
            }

            // Close connection
            close(client_fd);
        }

        return 0;
    }