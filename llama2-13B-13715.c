//LLAMA2-13B DATASET v1.0 Category: Game of Life ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 8888

int main(int argc, char *argv[]) {
    int sock, conn_sock;
    struct sockaddr_in server, client;
    socklen_t client_len = sizeof(client);
    char buffer[256];

    // Create the server socket
    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("Socket creation failed");
        exit(1);
    }

    // Set up the server address
    memset(&server, 0, sizeof(server));
    server.sin_family = AF_INET;
    server.sin_addr.s_addr = INADDR_ANY;
    server.sin_port = htons(PORT);

    // Bind the server socket
    if (bind(sock, (struct sockaddr *)&server, sizeof(server)) < 0) {
        perror("Binding failed");
        exit(1);
    }

    // Listen for incoming connections
    if (listen(sock, 3) < 0) {
        perror("Listening failed");
        exit(1);
    }

    printf("Listening for connections on port %d...\n", PORT);

    // Accept an incoming connection
    conn_sock = accept(sock, (struct sockaddr *)&client, &client_len);
    if (conn_sock < 0) {
        perror("Accept failed");
        exit(1);
    }

    // Create a grid of cells
    int grid[100][100];
    for (int i = 0; i < 100; i++) {
        for (int j = 0; j < 100; j++) {
            grid[i][j] = 0;
        }
    }

    // Loop until the user quits
    while (1) {
        // Send the current grid to the client
        for (int i = 0; i < 100; i++) {
            for (int j = 0; j < 100; j++) {
                buffer[i * 100 + j] = grid[i][j] + '0';
            }
        }
        send(conn_sock, buffer, 10000, 0);

        // Receive the user's input and update the grid
        recv(conn_sock, buffer, 10000, 0);
        for (int i = 0; i < 100; i++) {
            for (int j = 0; j < 100; j++) {
                int index = i * 100 + j;
                grid[i][j] = buffer[index] - '0';
            }
        }

        // Update the grid and display the results
        for (int i = 0; i < 100; i++) {
            for (int j = 0; j < 100; j++) {
                if (grid[i][j] == 1) {
                    grid[i][j] = alive(grid, i, j);
                }
            }
        }

        // Display the updated grid
        for (int i = 0; i < 100; i++) {
            for (int j = 0; j < 100; j++) {
                printf("%d ", grid[i][j]);
            }
            printf("\n");
        }

        // Check if the user wants to quit
        char quit = 0;
        recv(conn_sock, &quit, 1, 0);
        if (quit) {
            break;
        }
    }

    close(sock);
    close(conn_sock);
    return 0;
}

int alive(int grid[100][100], int x, int y) {
    int alive = 0;
    for (int i = -1; i <= 1; i++) {
        for (int j = -1; j <= 1; j++) {
            if (grid[x + i][y + j] == 1) {
                alive++;
            }
        }
    }
    return alive;
}