//GPT-4o-mini DATASET v1.0 Category: Log analysis ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <pthread.h>
#include <time.h>

#define PORT 8080
#define BUFFER_SIZE 512
#define LOGFILE "logs.txt"

void *log_server(void *arg);
void *log_analyzer(void *arg);
void generate_logs(const char *server_ip);

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <server_ip>\n", argv[0]);
        exit(EXIT_FAILURE);
    }

    pthread_t server_thread, analyzer_thread;

    // Start log server
    if (pthread_create(&server_thread, NULL, log_server, (void *)argv[1]) != 0) {
        perror("Failed to create server thread");
        exit(EXIT_FAILURE);
    }

    // Start log analyzer
    if (pthread_create(&analyzer_thread, NULL, log_analyzer, NULL) != 0) {
        perror("Failed to create analyzer thread");
        exit(EXIT_FAILURE);
    }

    // Generate logs
    generate_logs(argv[1]);

    // Wait for threads to finish
    pthread_join(server_thread, NULL);
    pthread_join(analyzer_thread, NULL);

    return 0;
}

void *log_server(void *arg) {
    char *server_ip = (char *)arg;
    int server_fd, new_socket;
    struct sockaddr_in address;
    int addrlen = sizeof(address);
    char buffer[BUFFER_SIZE];

    // Create socket file descriptor
    if ((server_fd = socket(AF_INET, SOCK_STREAM, 0)) == 0) {
        perror("socket failed");
        exit(EXIT_FAILURE);
    }

    // Configure server address
    address.sin_family = AF_INET;
    address.sin_addr.s_addr = INADDR_ANY;
    address.sin_port = htons(PORT);

    // Bind socket to the address
    if (bind(server_fd, (struct sockaddr *)&address, sizeof(address)) < 0) {
        perror("bind failed");
        close(server_fd);
        exit(EXIT_FAILURE);
    }

    // Start listening for connections
    if (listen(server_fd, 3) < 0) {
        perror("listen");
        close(server_fd);
        exit(EXIT_FAILURE);
    }

    printf("Log server running on %s:%d...\n", server_ip, PORT);

    // Accept new connection
    while ((new_socket = accept(server_fd, (struct sockaddr *)&address, (socklen_t*)&addrlen)) >= 0) {
        memset(buffer, 0, BUFFER_SIZE);
        read(new_socket, buffer, BUFFER_SIZE);
        printf("Log received: %s\n", buffer);
        // Write log message to file
        FILE *logfile = fopen(LOGFILE, "a");
        if (logfile) {
            fprintf(logfile, "%s\n", buffer);
            fclose(logfile);
        }
        close(new_socket);
    }

    close(server_fd);
    return NULL;
}

void *log_analyzer(void *arg) {
    char line[BUFFER_SIZE];
    FILE *logfile;

    while (1) {
        sleep(5); // Analyze every 5 seconds
        logfile = fopen(LOGFILE, "r");
        if (logfile) {
            printf("Analyzing logs...\n");
            while (fgets(line, sizeof(line), logfile)) {
                // Simple analysis: counting occurrences of "ERROR"
                if (strstr(line, "ERROR") != NULL) {
                    printf("An error log detected: %s", line);
                }
            }
            fclose(logfile);
        } else {
            perror("Couldn't open log file");
        }
    }

    return NULL;
}

void generate_logs(const char *server_ip) {
    int sock = 0;
    struct sockaddr_in serv_addr;
    char *logs[] = {
        "INFO: Application started",
        "INFO: User logged in",
        "ERROR: Failed to open file",
        "WARNING: Low disk space",
        "INFO: App finished processing",
        "ERROR: Null pointer exception",
    };

    if ((sock = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
        printf("\n Socket creation error \n");
        return;
    }

    serv_addr.sin_family = AF_INET;
    serv_addr.sin_port = htons(PORT);

    // Convert IPv4 and IPv6 addresses from text to binary form
    if (inet_pton(AF_INET, server_ip, &serv_addr.sin_addr) <= 0) {
        printf("\nInvalid address/ Address not supported \n");
        return;
    }

    // Connect to server
    if (connect(sock, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
        printf("\nConnection Failed \n");
        return;
    }

    // Generate logs and send to server
    for (int i = 0; i < 6; i++) {
        send(sock, logs[i], strlen(logs[i]), 0);
        printf("Log sent: %s\n", logs[i]);
        sleep(1); // Wait for a second before sending the next log
    }

    close(sock);
}