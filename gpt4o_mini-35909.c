//GPT-4o-mini DATASET v1.0 Category: Building a FTP Client ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

#define BUFFER_SIZE 1024

void error(const char *msg) {
    perror(msg);
    exit(1);
}

int create_socket() {
    int sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        error("ERROR opening socket");
    }
    return sockfd;
}

void connect_to_server(int sockfd, const char *hostname, int port) {
    struct sockaddr_in server_addr;
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(port);
    inet_pton(AF_INET, hostname, &server_addr.sin_addr);

    if (connect(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        error("ERROR connecting to the server");
    }
}

void send_command(int sockfd, const char *cmd) {
    send(sockfd, cmd, strlen(cmd), 0);
    char response[BUFFER_SIZE];
    recv(sockfd, response, BUFFER_SIZE, 0);
    printf("%s\n", response);
}

void list_files(int sockfd) {
    send_command(sockfd, "LIST\r\n");
}

void download_file(int sockfd, const char *filename) {
    char cmd[BUFFER_SIZE];
    snprintf(cmd, sizeof(cmd), "RETR %s\r\n", filename);
    send_command(sockfd, cmd);

    FILE *file = fopen(filename, "wb");
    if (!file) {
        error("ERROR opening file to write");
    }

    char buffer[BUFFER_SIZE];
    int bytes_received;
    while ((bytes_received = recv(sockfd, buffer, BUFFER_SIZE, 0)) > 0) {
        fwrite(buffer, sizeof(char), bytes_received, file);
    }

    fclose(file);
    printf("File %s downloaded successfully.\n", filename);
}

void upload_file(int sockfd, const char *filename) {
    char cmd[BUFFER_SIZE];
    snprintf(cmd, sizeof(cmd), "STOR %s\r\n", filename);
    send_command(sockfd, cmd);

    FILE *file = fopen(filename, "rb");
    if (!file) {
        error("ERROR opening file to read");
    }

    char buffer[BUFFER_SIZE];
    size_t bytes_read;
    while ((bytes_read = fread(buffer, sizeof(char), BUFFER_SIZE, file)) > 0) {
        send(sockfd, buffer, bytes_read, 0);
    }

    fclose(file);
    printf("File %s uploaded successfully.\n", filename);
}

int main(int argc, char *argv[]) {
    if (argc < 4) {
        fprintf(stderr, "Usage: %s <hostname> <username> <password>\n", argv[0]);
        exit(1);
    }

    const char *hostname = argv[1];
    const char *username = argv[2];
    const char *password = argv[3];

    int sockfd = create_socket();
    connect_to_server(sockfd, hostname, 21);

    // Logging in
    char cmd[BUFFER_SIZE];
    snprintf(cmd, sizeof(cmd), "USER %s\r\n", username);
    send_command(sockfd, cmd);
    snprintf(cmd, sizeof(cmd), "PASS %s\r\n", password);
    send_command(sockfd, cmd);

    // Main loop
    while (1) {
        printf("ftp> ");
        char input[BUFFER_SIZE];
        fgets(input, BUFFER_SIZE, stdin);
        input[strcspn(input, "\n")] = 0; // Remove newline character

        if (strcmp(input, "list") == 0) {
            list_files(sockfd);
        } else if (strncmp(input, "get ", 4) == 0) {
            download_file(sockfd, input + 4);
        } else if (strncmp(input, "put ", 4) == 0) {
            upload_file(sockfd, input + 4);
        } else if (strcmp(input, "quit") == 0) {
            break;
        } else {
            printf("Unknown command. Use 'list', 'get <filename>', 'put <filename>', or 'quit'.\n");
        }
    }

    close(sockfd);
    return 0;
}