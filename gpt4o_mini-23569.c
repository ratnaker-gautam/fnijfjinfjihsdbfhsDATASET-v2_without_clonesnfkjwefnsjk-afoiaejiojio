//GPT-4o-mini DATASET v1.0 Category: Intrusion detection system ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <arpa/inet.h>
#include <netinet/in.h>
#include <netdb.h>
#include <signal.h>

#define MAX_CONNECTIONS 5
#define BUFFER_SIZE 1024

void handle_signal(int signal) {
    if (signal == SIGINT) {
        printf("\nExiting the Intrusion Detection System...\n");
        exit(0);
    }
}

void log_event(const char *event) {
    FILE *log_file = fopen("ids_log.txt", "a");
    if (log_file) {
        fprintf(log_file, "%s\n", event);
        fclose(log_file);
    } else {
        perror("Failed to open log file");
    }
}

int check_suspicious_activity(const char *buffer) {
    // Simple suspicious activity check
    if (strstr(buffer, "DROP TABLE") != NULL || strstr(buffer, "SELECT * FROM") != NULL) {
        return 1; // Suspicious
    }
    return 0; // Not suspicious
}

void monitor_network() {
    int sockfd, newsockfd;
    struct sockaddr_in server_addr, client_addr;
    socklen_t client_len;
    char buffer[BUFFER_SIZE];
    char event[BUFFER_SIZE];

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("ERROR opening socket");
        return;
    }

    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(8080);

    if (bind(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("ERROR on binding");
        close(sockfd);
        return;
    }

    listen(sockfd, MAX_CONNECTIONS);
    printf("Monitoring for suspicious activities on port 8080...\n");

    while (1) {
        client_len = sizeof(client_addr);
        newsockfd = accept(sockfd, (struct sockaddr *)&client_addr, &client_len);
        if (newsockfd < 0) {
            perror("ERROR on accept");
            continue;
        }

        memset(buffer, 0, BUFFER_SIZE);
        int n = read(newsockfd, buffer, BUFFER_SIZE - 1);
        if (n < 0) {
            perror("ERROR reading from socket");
            close(newsockfd);
            continue;
        }

        if (check_suspicious_activity(buffer)) {
            snprintf(event, sizeof(event), "Suspicious activity detected: %s", buffer);
            printf("%s\n", event);
            log_event(event);
        } else {
            printf("Normal activity: %s\n", buffer);
        }

        close(newsockfd);
    }

    close(sockfd);
}

int main() {
    signal(SIGINT, handle_signal); // Handle Ctrl+C to exit gracefully

    monitor_network();

    return 0;
}