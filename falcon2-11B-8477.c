//Falcon2-11B DATASET v1.0 Category: Online Examination System ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define MAX_CONNECTIONS 5
#define BUFFER_SIZE 1024

void handle_client(int client_socket) {
    char buffer[BUFFER_SIZE];
    int num_questions = 10; // Number of questions in the exam
    int score = 0; // Current score of the student

    while (1) {
        // Receive data from client
        memset(buffer, 0, sizeof(buffer));
        int n = read(client_socket, buffer, sizeof(buffer));

        // Check if client wants to quit
        if (n == 0) {
            printf("Client %d disconnected.\n", client_socket);
            break;
        }

        // Parse client's request
        char request[BUFFER_SIZE];
        memcpy(request, buffer, n);
        request[n] = '\0';

        if (strcmp(request, "start") == 0) {
            score = 0;
            printf("Exam started for client %d.\n", client_socket);
        } else if (strcmp(request, "score") == 0) {
            printf("Current score for client %d is %d.\n", client_socket, score);
        } else if (strcmp(request, "end") == 0) {
            printf("Exam ended for client %d.\n", client_socket);
            break;
        } else if (strcmp(request, "quit") == 0) {
            printf("Client %d disconnected.\n", client_socket);
            break;
        } else {
            printf("Invalid request from client %d.\n", client_socket);
        }
    }

    close(client_socket);
}

int main() {
    int server_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (server_socket == -1) {
        perror("Error creating socket");
        return 1;
    }

    struct sockaddr_in server_addr;
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(5000);

    bind(server_socket, (struct sockaddr*)&server_addr, sizeof(server_addr));

    listen(server_socket, MAX_CONNECTIONS);

    while (1) {
        int client_socket = accept(server_socket, NULL, NULL);
        if (client_socket == -1) {
            perror("Error accepting connection");
            continue;
        }

        pid_t child_pid = fork();
        if (child_pid == -1) {
            perror("Error forking");
            close(client_socket);
            continue;
        }

        if (child_pid == 0) {
            close(server_socket);
            handle_client(client_socket);
            exit(0);
        } else {
            close(client_socket);
        }
    }

    close(server_socket);
    return 0;
}