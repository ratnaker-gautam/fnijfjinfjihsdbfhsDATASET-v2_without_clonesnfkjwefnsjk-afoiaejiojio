//GPT-4o-mini DATASET v1.0 Category: Intrusion detection system ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <netinet/in.h>

#define PORT 8080
#define BUFFER_SIZE 1024
#define LOG_FILE "intrusion_log.txt"

void log_activity(const char *activity) {
    FILE *file = fopen(LOG_FILE, "a");
    if (file == NULL) {
        perror("Unable to open log file");
        return;
    }
    fprintf(file, "%s\n", activity);
    fclose(file);
}

int detect_intrusion(const char *data) {
    // Dummy signature for intrusion detection
    const char *malicious_signature = "DROP TABLE";
    return strstr(data, malicious_signature) != NULL;
}

void process_connection(int new_socket) {
    char buffer[BUFFER_SIZE] = {0};
    int bytes_received;

    // Receive data from client
    bytes_received = read(new_socket, buffer, BUFFER_SIZE);

    if (bytes_received < 0) {
        perror("Receive failed");
        return;
    }

    buffer[bytes_received] = '\0';
    printf("Received data: %s\n", buffer);

    // Check for intrusion
    if (detect_intrusion(buffer)) {
        printf("Intrusion detected! Logging activity...\n");
        log_activity(buffer);
        const char *response = "Potential intrusion detected!";
        write(new_socket, response, strlen(response));
    } else {
        const char *response = "Data received successfully.";
        write(new_socket, response, strlen(response));
    }

    close(new_socket);
}

int main() {
    int server_fd, new_socket;
    struct sockaddr_in address;
    int opt = 1;
    int addrlen = sizeof(address);

    // Create socket file descriptor
    if ((server_fd = socket(AF_INET, SOCK_STREAM, 0)) == 0) {
        perror("Socket failed");
        exit(EXIT_FAILURE);
    }

    // Forcefully attach socket to the port
    if (setsockopt(server_fd, SOL_SOCKET, SO_REUSEADDR | SO_REUSEPORT, &opt, sizeof(opt))) {
        perror("setsockopt");
        exit(EXIT_FAILURE);
    }

    // Define the address for the socket
    address.sin_family = AF_INET;
    address.sin_addr.s_addr = INADDR_ANY;
    address.sin_port = htons(PORT);
    
    // Bind the socket
    if (bind(server_fd, (struct sockaddr *)&address, sizeof(address)) < 0) {
        perror("Bind failed");
        exit(EXIT_FAILURE);
    }

    // Start listening for connections
    if (listen(server_fd, 3) < 0) {
        perror("Listen");
        exit(EXIT_FAILURE);
    }
    
    printf("Server is listening on port %d...\n", PORT);
    
    // Accept connections
    while (1) {
        if ((new_socket = accept(server_fd, (struct sockaddr *)&address, (socklen_t*)&addrlen)) < 0) {
            perror("Accept");
            exit(EXIT_FAILURE);
        }

        process_connection(new_socket);
    }

    return 0;
}