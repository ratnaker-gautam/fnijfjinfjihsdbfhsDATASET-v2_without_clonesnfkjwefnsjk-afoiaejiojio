//LLAMA2-13B DATASET v1.0 Category: Database simulation ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <sys/wait.h>
#include <semaphore.h>

#define PORT 8080
#define MAX_CLIENTS 5
#define BUFFER_SIZE 1024

struct client_data {
    int sock;
    char buffer[BUFFER_SIZE];
};

sem_t sem;

void init_sem(void) {
    sem_init(&sem, 0, MAX_CLIENTS);
}

void serve_client(int sock) {
    char buffer[BUFFER_SIZE];
    int bytes_read;

    printf("New client connected...\n");

    while (1) {
        bytes_read = read(sock, buffer, BUFFER_SIZE);
        if (bytes_read < 0) {
            perror("read");
            close(sock);
            break;
        }
        printf("Client message: %s\n", buffer);

        // Simulate a database query
        sleep(1);

        // Send response
        char* response = "Hello, client!";
        send(sock, response, strlen(response), 0);
    }
}

int main(int argc, char* argv[]) {
    init_sem();

    int sock = socket(AF_INET, SOCK_STREAM, 0);
    struct sockaddr_in server_addr = {
        .sin_family = AF_INET,
        .sin_port = htons(PORT),
        .sin_addr.s_addr = INADDR_ANY
    };

    if (bind(sock, (struct sockaddr*)&server_addr, sizeof(server_addr)) < 0) {
        perror("bind");
        exit(1);
    }

    if (listen(sock, MAX_CLIENTS) < 0) {
        perror("listen");
        exit(1);
    }

    printf("Server listening on port %d...\n", PORT);

    while (1) {
        int client_sock = accept(sock, NULL, NULL);
        if (client_sock < 0) {
            perror("accept");
            exit(1);
        }

        // Fork a new process to handle the client
        pid_t pid = fork();
        if (pid < 0) {
            perror("fork");
            exit(1);
        }

        if (pid == 0) {
            // Child process
            serve_client(client_sock);
            exit(0);
        } else {
            // Parent process
            sem_wait(&sem);
            printf("Client connected...\n");
            sem_post(&sem);
        }
    }

    return 0;
}