//GPT-4o-mini DATASET v1.0 Category: Building a FTP Client ; Style: introspective
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <netinet/in.h>

#define DEFAULT_PORT 21
#define BUFFER_SIZE 1024

void error_handling(const char *message) {
    perror(message);
    exit(EXIT_FAILURE);
}

void print_help() {
    printf("FTP Client Commands:\n");
    printf("  list       - List files in the current directory\n");
    printf("  get <file> - Download a file\n");
    printf("  put <file> - Upload a file\n");
    printf("  quit       - Disconnect and exit\n");
}

void execute_command(int sockfd, const char *command) {
    char buffer[BUFFER_SIZE] = {0};
    write(sockfd, command, strlen(command));
    write(sockfd, "\r\n", 2);  // Send command termination

    int bytes_read = read(sockfd, buffer, sizeof(buffer) - 1);
    buffer[bytes_read] = '\0'; // Null-terminate the response

    printf("Server response:\n%s", buffer);
}

void ftp_client(const char *server_ip) {
    struct sockaddr_in server_addr;
    int sockfd;

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) 
        error_handling("Socket creation failed");

    memset(&server_addr, 0, sizeof(server_addr)); // Clear struct
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = inet_addr(server_ip);
    server_addr.sin_port = htons(DEFAULT_PORT);

    if (connect(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) 
        error_handling("Connection to server failed");

    printf("Connected to FTP server at %s:%d\n", server_ip, DEFAULT_PORT);
    print_help();

    char command[BUFFER_SIZE];
    while (1) {
        printf("\nftp> ");
        fgets(command, sizeof(command), stdin);
        command[strcspn(command, "\n")] = 0; // Remove newline

        if (strcmp(command, "quit") == 0) {
            printf("Disconnecting...\n");
            break;
        } else if (strcmp(command, "list") == 0) {
            execute_command(sockfd, "LIST");
        } else if (strncmp(command, "get ", 4) == 0) {
            execute_command(sockfd, command);
        } else if (strncmp(command, "put ", 4) == 0) {
            execute_command(sockfd, command);
        } else {
            printf("Unknown command: %s\n", command);
            print_help();
        }
    }

    close(sockfd);
    printf("Disconnected from FTP server.\n");
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <FTP-Server-IP>\n", argv[0]);
        return EXIT_FAILURE;
    }

    ftp_client(argv[1]);
    return EXIT_SUCCESS;
}