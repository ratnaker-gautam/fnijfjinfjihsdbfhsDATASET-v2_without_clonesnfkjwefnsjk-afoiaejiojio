//GPT-4o-mini DATASET v1.0 Category: Building a POP3 Client ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

#define PORT 110
#define BUFFER_SIZE 1024

void clear_buffer(char *buffer) {
    for (int i = 0; i < BUFFER_SIZE; i++) {
        buffer[i] = '\0';
    }
}

int connect_to_pop3_server(char *server_ip) {
    int sock;
    struct sockaddr_in server;

    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock == -1) {
        perror("Could not create socket");
        return -1;
    }

    server.sin_addr.s_addr = inet_addr(server_ip);
    server.sin_family = AF_INET;
    server.sin_port = htons(PORT);

    if (connect(sock, (struct sockaddr *)&server, sizeof(server)) < 0) {
        perror("Connection failed");
        return -1;
    }
    return sock;
}

void send_command(int sock, const char *command) {
    send(sock, command, strlen(command), 0);
}

void read_response(int sock, char *response) {
    clear_buffer(response);
    recv(sock, response, BUFFER_SIZE - 1, 0);
}

void authenticate(int sock, const char *username, const char *password) {
    char command[BUFFER_SIZE];
    char response[BUFFER_SIZE];

    sprintf(command, "USER %s\r\n", username);
    send_command(sock, command);
    read_response(sock, response);
    printf("Server: %s", response);

    sprintf(command, "PASS %s\r\n", password);
    send_command(sock, command);
    read_response(sock, response);
    printf("Server: %s", response);
}

void list_messages(int sock) {
    char command[] = "LIST\r\n";
    char response[BUFFER_SIZE];

    send_command(sock, command);
    read_response(sock, response);
    printf("Server: %s", response);
}

void fetch_message(int sock, int message_number) {
    char command[BUFFER_SIZE];
    char response[BUFFER_SIZE];

    sprintf(command, "RETR %d\r\n", message_number);
    send_command(sock, command);
    read_response(sock, response);
    printf("Message %d:\n%s", message_number, response);
}

void disconnect_from_server(int sock) {
    char command[] = "QUIT\r\n";
    char response[BUFFER_SIZE];

    send_command(sock, command);
    read_response(sock, response);
    printf("Server: %s", response);
    close(sock);
}

int main(int argc, char *argv[]) {
    if (argc != 4) {
        printf("Usage: %s <server_ip> <username> <password>\n", argv[0]);
        return 1;
    }

    char *server_ip = argv[1];
    char *username = argv[2];
    char *password = argv[3];

    int sock = connect_to_pop3_server(server_ip);
    if (sock < 0) {
        return 1;
    }

    char response[BUFFER_SIZE];
    read_response(sock, response);
    printf("Server: %s", response);

    authenticate(sock, username, password);
    
    list_messages(sock);
    
    int message_number;
    printf("Enter message number to fetch: ");
    scanf("%d", &message_number);
    fetch_message(sock, message_number);

    disconnect_from_server(sock);
    return 0;
}