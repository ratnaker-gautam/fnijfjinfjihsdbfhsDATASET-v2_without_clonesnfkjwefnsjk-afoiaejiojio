//GPT-4o-mini DATASET v1.0 Category: Firewall ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <netinet/ip.h>
#include <netinet/tcp.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <unistd.h>
#include <errno.h>
#include <time.h>

#define BUFFER_SIZE 1024
#define FIREWALL_PORT 8080
#define MAX_LOG_ENTRIES 100
#define FILTERED_IP "192.168.1.100" // Example blocked IP

typedef struct {
    char ip[INET_ADDRSTRLEN];
    char action[10]; // "BLOCKED" or "ALLOWED"
    time_t timestamp;
} LogEntry;

LogEntry logEntries[MAX_LOG_ENTRIES];
int logCount = 0;

void logAction(const char* ip, const char* action) {
    if (logCount < MAX_LOG_ENTRIES) {
        strncpy(logEntries[logCount].ip, ip, INET_ADDRSTRLEN);
        strncpy(logEntries[logCount].action, action, sizeof(logEntries[logCount].action));
        logEntries[logCount].timestamp = time(NULL);
        logCount++;
    } else {
        fprintf(stderr, "Log is full, unable to log more entries.\n");
    }
}

void printLog() {
    printf("Firewall Log:\n");
    for (int i = 0; i < logCount; i++) {
        char timeBuffer[26];
        struct tm* tm_info;
        tm_info = localtime(&logEntries[i].timestamp);
        strftime(timeBuffer, 26, "%Y-%m-%d %H:%M:%S", tm_info);
        
        printf("%s - IP: %s, Action: %s\n", timeBuffer, logEntries[i].ip, logEntries[i].action);
    }
}

int main() {
    int sockfd;
    struct sockaddr_in server_addr, client_addr;
    socklen_t addr_len = sizeof(client_addr);
    char buffer[BUFFER_SIZE];

    sockfd = socket(AF_INET, SOCK_DGRAM, 0);
    if (sockfd < 0) {
        perror("Failed to create socket");
        exit(EXIT_FAILURE);
    }

    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(FIREWALL_PORT);

    if (bind(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("Binding failed");
        close(sockfd);
        exit(EXIT_FAILURE);
    }

    printf("Firewall is operational... Survive and protect!\n");

    while (1) {
        ssize_t recv_len = recvfrom(sockfd, buffer, BUFFER_SIZE, 0, (struct sockaddr *)&client_addr, &addr_len);
        if (recv_len < 0) {
            perror("Failed to receive");
            break;
        }

        char client_ip[INET_ADDRSTRLEN];
        inet_ntop(AF_INET, &(client_addr.sin_addr), client_ip, INET_ADDRSTRLEN);

        // Check if the IP is blocked
        if (strcmp(client_ip, FILTERED_IP) == 0) {
            printf("Intruder detected: %s\n", client_ip);
            logAction(client_ip, "BLOCKED");
        } else {
            printf("Allowed connection from: %s\n", client_ip);
            logAction(client_ip, "ALLOWED");
        }

        // Formulate a response (mock) to the sender
        const char* response_message = (strcmp(client_ip, FILTERED_IP) == 0) ? 
                                       "Access denied" : "Welcome survivor";
        sendto(sockfd, response_message, strlen(response_message), 0, (struct sockaddr *)&client_addr, addr_len);
    }

    close(sockfd);
    printLog();
    return 0;
}