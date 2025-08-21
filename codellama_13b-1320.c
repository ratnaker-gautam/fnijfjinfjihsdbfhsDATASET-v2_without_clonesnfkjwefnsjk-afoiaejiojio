//Code Llama-13B DATASET v1.0 Category: Building a POP3 Client ; Style: authentic
// Building a POP3 Client
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <errno.h>

#define POP3_PORT 110
#define POP3_CMD_SIZE 1024

// Function to connect to POP3 server
int connect_to_server(char *server_ip, int port) {
    int sock_fd;
    struct sockaddr_in server_addr;
    sock_fd = socket(AF_INET, SOCK_STREAM, 0);
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(port);
    inet_pton(AF_INET, server_ip, &server_addr.sin_addr);
    connect(sock_fd, (struct sockaddr *)&server_addr, sizeof(server_addr));
    return sock_fd;
}

// Function to send a command to POP3 server
void send_command(int sock_fd, char *command) {
    int command_len = strlen(command);
    send(sock_fd, command, command_len, 0);
}

// Function to receive a response from POP3 server
void receive_response(int sock_fd, char *response) {
    int response_len = recv(sock_fd, response, POP3_CMD_SIZE, 0);
    if (response_len == 0) {
        printf("No response from server.\n");
    }
}

// Function to send USER command to POP3 server
void send_user_command(int sock_fd, char *username) {
    char command[POP3_CMD_SIZE];
    sprintf(command, "USER %s", username);
    send_command(sock_fd, command);
}

// Function to send PASS command to POP3 server
void send_pass_command(int sock_fd, char *password) {
    char command[POP3_CMD_SIZE];
    sprintf(command, "PASS %s", password);
    send_command(sock_fd, command);
}

// Function to send STAT command to POP3 server
void send_stat_command(int sock_fd) {
    char command[POP3_CMD_SIZE];
    sprintf(command, "STAT");
    send_command(sock_fd, command);
}

// Function to send LIST command to POP3 server
void send_list_command(int sock_fd) {
    char command[POP3_CMD_SIZE];
    sprintf(command, "LIST");
    send_command(sock_fd, command);
}

// Function to send RETR command to POP3 server
void send_retr_command(int sock_fd, int msg_num) {
    char command[POP3_CMD_SIZE];
    sprintf(command, "RETR %d", msg_num);
    send_command(sock_fd, command);
}

// Function to send DELE command to POP3 server
void send_dele_command(int sock_fd, int msg_num) {
    char command[POP3_CMD_SIZE];
    sprintf(command, "DELE %d", msg_num);
    send_command(sock_fd, command);
}

// Function to send QUIT command to POP3 server
void send_quit_command(int sock_fd) {
    char command[POP3_CMD_SIZE];
    sprintf(command, "QUIT");
    send_command(sock_fd, command);
}

int main(int argc, char *argv[]) {
    if (argc != 4) {
        printf("Usage: %s <server_ip> <username> <password>\n", argv[0]);
        return 1;
    }

    // Connect to POP3 server
    int sock_fd = connect_to_server(argv[1], POP3_PORT);
    if (sock_fd == -1) {
        printf("Error connecting to server.\n");
        return 1;
    }

    // Send USER command
    send_user_command(sock_fd, argv[2]);

    // Send PASS command
    send_pass_command(sock_fd, argv[3]);

    // Send STAT command
    send_stat_command(sock_fd);

    // Send LIST command
    send_list_command(sock_fd);

    // Send RETR command for message 1
    send_retr_command(sock_fd, 1);

    // Send DELE command for message 1
    send_dele_command(sock_fd, 1);

    // Send QUIT command
    send_quit_command(sock_fd);

    // Close socket
    close(sock_fd);

    return 0;
}