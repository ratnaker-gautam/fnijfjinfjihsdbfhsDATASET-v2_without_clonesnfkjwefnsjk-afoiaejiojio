//GPT-4o-mini DATASET v1.0 Category: Building a FTP Client ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <netinet/in.h>

#define SERVER_PORT 21
#define BUFFER_SIZE 1024

void print_ascii_art() {
    printf("****************************************\n");
    printf("* Welcome to the FTP Client!           *\n");
    printf("*      A Dance with Data awaits!       *\n");
    printf("****************************************\n");
}

void error_handling(const char *message) {
    perror(message);
    exit(EXIT_FAILURE);
}

void connect_to_server(int *sockfd, const char *ip_address) {
    struct sockaddr_in server_addr;

    *sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (*sockfd < 0) {
        error_handling("Error creating socket");
    }

    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(SERVER_PORT);
    if (inet_pton(AF_INET, ip_address, &server_addr.sin_addr) <= 0) {
        error_handling("Invalid address / Address not supported");
    }

    if (connect(*sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        error_handling("Connection failed");
    }

    printf("Connected to %s on port %d\n", ip_address, SERVER_PORT);
}

void communicate_with_server(int sockfd) {
    char buffer[BUFFER_SIZE];

    // Receive welcome message from server
    int len = read(sockfd, buffer, BUFFER_SIZE - 1);
    buffer[len] = '\0';
    printf("Server: %s", buffer);

    // Sending USER command
    const char *user_cmd = "USER anonymous\r\n";
    write(sockfd, user_cmd, strlen(user_cmd));
    len = read(sockfd, buffer, BUFFER_SIZE - 1);
    buffer[len] = '\0';
    printf("Server: %s", buffer);

    // Sending PASS command
    const char *pass_cmd = "PASS guest@ftp\r\n";
    write(sockfd, pass_cmd, strlen(pass_cmd));
    len = read(sockfd, buffer, BUFFER_SIZE - 1);
    buffer[len] = '\0';
    printf("Server: %s", buffer);

    // Sending PWD command
    const char *pwd_cmd = "PWD\r\n";
    write(sockfd, pwd_cmd, strlen(pwd_cmd));
    len = read(sockfd, buffer, BUFFER_SIZE - 1);
    buffer[len] = '\0';
    printf("Server: %s", buffer);

    // Sending QUIT command
    const char *quit_cmd = "QUIT\r\n";
    write(sockfd, quit_cmd, strlen(quit_cmd));
    len = read(sockfd, buffer, BUFFER_SIZE - 1);
    buffer[len] = '\0';
    printf("Server: %s", buffer);
}

int main(int argc, char *argv[]) {
    int sockfd;
    const char *server_ip = "127.0.0.1";  // Change this to server IP

    if (argc > 1) {
        server_ip = argv[1];
    }

    print_ascii_art();
    connect_to_server(&sockfd, server_ip);
    communicate_with_server(sockfd);

    close(sockfd);
    printf("Disconnected from server. Goodbye!\n");
    return 0;
}