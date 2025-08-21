//LLAMA2-13B DATASET v1.0 Category: Game of Life ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 4242

int main(int argc, char *argv[]) {
    int sock, conn_sock;
    struct sockaddr_in server_addr, client_addr;
    socklen_t client_len = sizeof(client_addr);
    char buffer[256];

    // Create the server socket
    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("socket creation failed");
        exit(EXIT_FAILURE);
    }

    // Set up the server address
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(PORT);

    // Bind the server socket to the address and port
    if (bind(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("bind failed");
        exit(EXIT_FAILURE);
    }

    // Listen for incoming connections
    if (listen(sock, 3) < 0) {
        perror("listen failed");
        exit(EXIT_FAILURE);
    }

    printf("Server listening on port %d...\n", PORT);

    // Accept an incoming connection
    conn_sock = accept(sock, (struct sockaddr *)&client_addr, &client_len);
    if (conn_sock < 0) {
        perror("accept failed");
        exit(EXIT_FAILURE);
    }

    // Read the initial cell array from the client
    read(conn_sock, buffer, 256);
    char *cells = buffer;

    // Create a 2D array to store the cell states
    char **grid = (char **)malloc(256 * sizeof(char *));
    for (int i = 0; i < 256; i++) {
        grid[i] = (char *)malloc(256 * sizeof(char));
        for (int j = 0; j < 256; j++) {
            grid[i][j] = cells[i * 256 + j];
        }
    }

    // Game loop
    while (1) {
        // Update the cell states based on the current state of the grid
        for (int i = 0; i < 256; i++) {
            for (int j = 0; j < 256; j++) {
                if (grid[i][j] == 'A') {
                    // Alive cell with 2 or 3 alive neighbors
                    if (grid[i][j + 1] == 'A' && grid[i][j - 1] == 'A' && grid[i + 1][j] == 'A') {
                        grid[i][j] = 'B';
                    } else if (grid[i][j + 1] == 'A' && grid[i][j - 1] != 'A') {
                        grid[i][j] = 'A';
                    } else {
                        grid[i][j] = 'C';
                    }
                } else if (grid[i][j] == 'B') {
                    // Dead cell with 3 alive neighbors
                    if (grid[i][j + 1] == 'A' && grid[i][j - 1] == 'A' && grid[i + 1][j] == 'A') {
                        grid[i][j] = 'A';
                    } else {
                        grid[i][j] = 'C';
                    }
                }
            }
        }

        // Send the updated cell array back to the client
        send(conn_sock, grid, 256 * 256 * sizeof(char), 0);

        // Receive the next generation's cell array from the client
        read(conn_sock, buffer, 256);
        cells = buffer;
    }

    // Close the socket
    close(sock);
    close(conn_sock);

    return 0;
}