//GPT-4o-mini DATASET v1.0 Category: Firewall ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <signal.h>

#define PORT 8080
#define MAX_PATTERNS 10
#define BUFFER_SIZE 1024

typedef struct {
    char pattern[BUFFER_SIZE];
} BlockPattern;

BlockPattern block_patterns[MAX_PATTERNS];
int pattern_count = 0;

void add_pattern(const char* pattern) {
    if (pattern_count < MAX_PATTERNS) {
        strncpy(block_patterns[pattern_count].pattern, pattern, BUFFER_SIZE);
        pattern_count++;
        printf("Pattern added: %s\n", pattern);
    } else {
        printf("Max patterns reached. Cannot add more.\n");
    }
}

void block_request(const char* request) {
    for (int i = 0; i < pattern_count; i++) {
        if (strstr(request, block_patterns[i].pattern) != NULL) {
            printf("Blocked request: %s\n", request);
            return;
        }
    }
    printf("Allowed request: %s\n", request);
}

void handle_signal(int sig) {
    printf("\nShutting down Firewall...\n");
    exit(0);
}

int main() {
    signal(SIGINT, handle_signal);

    add_pattern("malicious");
    add_pattern("spam");
    add_pattern("attack");
    
    int sockfd, new_sock;
    struct sockaddr_in server_addr, client_addr;
    socklen_t addr_len;

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("Socket failed");
        exit(EXIT_FAILURE);
    }

    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(PORT);

    if (bind(sockfd, (struct sockaddr*)&server_addr, sizeof(server_addr)) < 0) {
        perror("Bind failed");
        close(sockfd);
        exit(EXIT_FAILURE);
    }

    if (listen(sockfd, 5) < 0) {
        perror("Listen failed");
        close(sockfd);
        exit(EXIT_FAILURE);
    }

    printf("Firewall running on port %d\n", PORT);

    while (1) {
        addr_len = sizeof(client_addr);
        new_sock = accept(sockfd, (struct sockaddr*)&client_addr, &addr_len);
        if (new_sock < 0) {
            perror("Accept failed");
            continue;
        }

        char buffer[BUFFER_SIZE] = {0};
        read(new_sock, buffer, BUFFER_SIZE);
        printf("Received request: %s\n", buffer);

        block_request(buffer);

        close(new_sock);
    }

    close(sockfd);
    return 0;
}