//GPT-4o-mini DATASET v1.0 Category: Intrusion detection system ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <signal.h>
#include <time.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <netinet/in.h>

#define PORT 8080
#define BUFFER_SIZE 1024
#define LOG_FILE "ids_log.txt"
#define THRESHOLD 5

volatile sig_atomic_t stop;
struct sockaddr_in server_addr, client_addr;

void handle_sigint(int sig) {
    stop = 1;
}

void log_event(const char* message) {
    FILE *log_file = fopen(LOG_FILE, "a");
    if(log_file == NULL) {
        perror("Failed to open log file");
        return;
    }
    time_t now = time(NULL);
    fprintf(log_file, "[%s] %s\n", ctime(&now), message);
    fclose(log_file);
}

void tcp_server() {
    int server_fd, client_fd;
    char buffer[BUFFER_SIZE];
    socklen_t addr_len = sizeof(client_addr);
    int connection_attempts = 0;

    if ((server_fd = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
        perror("Socket creation error");
        exit(EXIT_FAILURE);
    }

    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(PORT);

    if (bind(server_fd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("Bind failed");
        close(server_fd);
        exit(EXIT_FAILURE);
    }

    if (listen(server_fd, 3) < 0) {
        perror("Listen failed");
        close(server_fd);
        exit(EXIT_FAILURE);
    }

    log_event("TCP Server started, waiting for connections...");

    while (!stop) {
        if ((client_fd = accept(server_fd, (struct sockaddr *)&client_addr, &addr_len))) {
            connection_attempts++;
            log_event("Accepted new connection");
            if (connection_attempts > THRESHOLD) {
                log_event("Intrusion detected: Excessive connection attempts");
                connection_attempts = 0;
            }
            memset(buffer, 0, BUFFER_SIZE);
            read(client_fd, buffer, BUFFER_SIZE);
            printf("Client says: %s\n", buffer);
            close(client_fd);
        }
        usleep(50000); // Prevent CPU overuse
    }

    close(server_fd);
    log_event("Server shutting down.");
}

int main() {
    signal(SIGINT, handle_sigint);
    tcp_server();
    return 0;
}