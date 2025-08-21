//GPT-4o-mini DATASET v1.0 Category: Building a POP3 Client ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <netinet/in.h>
#include <sys/types.h>
#include <sys/socket.h>

#define PORT 110
#define MAX_BUFFER 1024
#define MAX_EMAILS 100

void check_response(int socket, const char *expected) {
    char response[MAX_BUFFER];
    recv(socket, response, sizeof(response), 0);
    if (strstr(response, expected) == NULL) {
        fprintf(stderr, "Unexpected server response: %s\n", response);
        close(socket);
        exit(EXIT_FAILURE);
    }
}

void connect_server(const char *server, int *socket_fd) {
    struct sockaddr_in server_addr;
    
    *socket_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (*socket_fd < 0) {
        perror("Socket creation failed");
        exit(EXIT_FAILURE);
    }

    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(PORT);
    server_addr.sin_addr.s_addr = inet_addr(server);

    if (connect(*socket_fd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("Connection to server failed");
        close(*socket_fd);
        exit(EXIT_FAILURE);
    }
}

void login(int socket, const char *username, const char *password) {
    char buffer[MAX_BUFFER];

    snprintf(buffer, sizeof(buffer), "USER %s\r\n", username);
    send(socket, buffer, strlen(buffer), 0);
    check_response(socket, "+OK");

    snprintf(buffer, sizeof(buffer), "PASS %s\r\n", password);
    send(socket, buffer, strlen(buffer), 0);
    check_response(socket, "+OK");
}

void list_emails(int socket) {
    char buffer[MAX_BUFFER];

    send(socket, "LIST\r\n", 6, 0);
    check_response(socket, "+OK");

    // Read and print the email list
    while (1) {
        memset(buffer, 0, sizeof(buffer));
        recv(socket, buffer, sizeof(buffer), 0);
        if (strstr(buffer, ".") != NULL) {
            break; // end of list
        }
        printf("%s", buffer);
    }
}

void retrieve_email(int socket, int email_number) {
    char buffer[MAX_BUFFER];

    snprintf(buffer, sizeof(buffer), "RETR %d\r\n", email_number);
    send(socket, buffer, strlen(buffer), 0);
    check_response(socket, "+OK");

    while (1) {
        memset(buffer, 0, sizeof(buffer));
        int bytes_received = recv(socket, buffer, sizeof(buffer) - 1, 0);
        buffer[bytes_received] = '\0';
        if (strstr(buffer, ".") != NULL) {
            break; // end of message
        }
        printf("%s", buffer);
    }
}

void delete_email(int socket, int email_number) {
    char buffer[MAX_BUFFER];

    snprintf(buffer, sizeof(buffer), "DELE %d\r\n", email_number);
    send(socket, buffer, strlen(buffer), 0);
    check_response(socket, "+OK");
}

void quit(int socket) {
    send(socket, "QUIT\r\n", 6, 0);
    check_response(socket, "+OK");
    close(socket);
}

int main(int argc, char *argv[]) {
    if (argc != 4) {
        fprintf(stderr, "Usage: %s <server> <username> <password>\n", argv[0]);
        return EXIT_FAILURE;
    }

    const char *server = argv[1];
    const char *username = argv[2];
    const char *password = argv[3];
    
    int socket_fd;
    
    connect_server(server, &socket_fd);
    
    login(socket_fd, username, password);
    list_emails(socket_fd);

    // Retrieve a sample email (for demonstration, we choose the first one)
    retrieve_email(socket_fd, 1);

    // Optionally delete the first email, uncomment to enable
    // delete_email(socket_fd, 1);
    
    quit(socket_fd);

    return EXIT_SUCCESS;
}