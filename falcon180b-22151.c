//Falcon-180B DATASET v1.0 Category: System event logger ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>

#define MAX_LENGTH 1024
#define PORT 8080
#define SERVER_IP "127.0.0.1"

// Function to log events to a file
void log_event(const char* event) {
    FILE* file = fopen("event_log.txt", "a");
    if (file == NULL) {
        printf("Error: Could not open event log file.\n");
        return;
    }

    time_t now = time(NULL);
    struct tm* tm = localtime(&now);
    char timestamp[30];
    strftime(timestamp, 30, "%Y-%m-%d %H:%M:%S", tm);

    fprintf(file, "%s - %s\n", timestamp, event);
    fclose(file);
}

// Function to send event to server
void send_event(const char* event) {
    int sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock == -1) {
        printf("Error: Could not create socket.\n");
        return;
    }

    struct sockaddr_in server_addr;
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(PORT);
    inet_pton(AF_INET, SERVER_IP, &server_addr.sin_addr);

    if (connect(sock, (struct sockaddr*)&server_addr, sizeof(server_addr)) == -1) {
        printf("Error: Could not connect to server.\n");
        close(sock);
        return;
    }

    send(sock, event, strlen(event), 0);
    close(sock);
}

int main() {
    while (1) {
        char input[MAX_LENGTH];
        printf("Enter an event to log or send to server: ");
        fgets(input, MAX_LENGTH, stdin);

        if (strcmp(input, "send") == 0) {
            send_event(input + 5);
        } else {
            log_event(input);
        }
    }

    return 0;
}