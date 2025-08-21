//GPT-4o-mini DATASET v1.0 Category: Building a POP3 Client ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

#define PORT 110
#define BUFFER_SIZE 1024

void send_command(int sock, const char *command, char *response) {
    write(sock, command, strlen(command));
    write(sock, "\r\n", 2);
    
    // Read the response from the server
    read(sock, response, BUFFER_SIZE);
}

void trim_whitespace(char *str) {
    char *end;
    
    while (isspace(*str)) str++;
    if (*str == 0) return;
    
    end = str + strlen(str) - 1;
    while (end > str && isspace(*end)) end--;
    *(end + 1) = '\0';
}

int main(int argc, char *argv[]) {
    if (argc != 3) {
        printf("Usage: %s <hostname> <username> <password>\n", argv[0]);
        return 1;
    }

    const char *hostname = argv[1];
    const char *username = argv[2];
    const char *password = argv[3];

    int sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("Socket creation failed");
        return 1;
    }

    struct sockaddr_in server;
    server.sin_family = AF_INET;
    server.sin_port = htons(PORT);
    if (inet_pton(AF_INET, hostname, &server.sin_addr) <= 0) {
        perror("Invalid address");
        return 1;
    }

    if (connect(sock, (struct sockaddr *)&server, sizeof(server)) < 0) {
        perror("Connection to server failed");
        return 1;
    }

    char response[BUFFER_SIZE];

    // Receive server greeting
    read(sock, response, BUFFER_SIZE);
    printf("Server: %s", response);

    // Send USER command
    char command[BUFFER_SIZE];
    snprintf(command, sizeof(command), "USER %s", username);
    send_command(sock, command, response);
    printf("Server: %s", response);

    // Send PASS command
    snprintf(command, sizeof(command), "PASS %s", password);
    send_command(sock, command, response);
    printf("Server: %s", response);

    // Send LIST command
    send_command(sock, "LIST", response);
    printf("Server: %s", response);
    
    char *line = strtok(response, "\r\n");
    while (line != NULL) {
        if (strncmp(line, "+OK", 3) != 0) {
            printf("Server response: %s\n", line);
        }
        line = strtok(NULL, "\r\n");
    }

    // Send RETR command for each email
    line = strtok(response, "\r\n");
    while (line != NULL) {
        if (strncmp(line, "+OK", 3) != 0) {
            int msg_num;
            sscanf(line, "%d", &msg_num);
            snprintf(command, sizeof(command), "RETR %d", msg_num);
            send_command(sock, command, response);
            printf("Retrieving message %d: %s", msg_num, response);

            // Find and display the subject of the email
            char *subject_line = strstr(response, "Subject:");
            if (subject_line) {
                subject_line += 9; // Move past "Subject: "
                trim_whitespace(subject_line);
                printf("Subject: %s\n", subject_line);
            }
        }
        line = strtok(NULL, "\r\n");
    }

    // Send QUIT command
    send_command(sock, "QUIT", response);
    printf("Server: %s", response);

    close(sock);
    return 0;
}