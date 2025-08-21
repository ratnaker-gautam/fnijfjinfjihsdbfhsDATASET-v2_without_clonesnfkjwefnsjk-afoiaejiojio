//Falcon-180B DATASET v1.0 Category: Internet Speed Test Application ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>

const int PORT = 8080;
const int BUFFER_SIZE = 1024;
const int TIME_OUT = 5;

void error_handling(const char* message) {
    perror(message);
    exit(EXIT_FAILURE);
}

int main() {
    int server_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (server_socket == -1) {
        error_handling("socket failed");
    }

    struct sockaddr_in server_addr;
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(PORT);

    if (bind(server_socket, (struct sockaddr*)&server_addr, sizeof(server_addr)) == -1) {
        error_handling("bind failed");
    }

    if (listen(server_socket, 10) == -1) {
        error_handling("listen failed");
    }

    printf("Server is listening on port %d\n", PORT);

    char buffer[BUFFER_SIZE];
    while (1) {
        int client_socket = accept(server_socket, NULL, NULL);
        if (client_socket == -1) {
            error_handling("accept failed");
        }

        printf("Client connected\n");

        send(client_socket, "Speed test in progress...\n", strlen("Speed test in progress...\n"), 0);

        time_t start_time = time(NULL);
        time_t end_time;

        int bytes_received = 0;
        while (bytes_received < BUFFER_SIZE) {
            int result = recv(client_socket, buffer + bytes_received, BUFFER_SIZE - bytes_received, 0);
            if (result == 0) {
                end_time = time(NULL);
                double speed = (double)bytes_received / (double)(end_time - start_time);
                printf("Speed: %.2f bytes/second\n", speed);
                break;
            } else if (result == -1) {
                error_handling("recv failed");
            }
            bytes_received += result;
        }

        close(client_socket);
    }

    return 0;
}