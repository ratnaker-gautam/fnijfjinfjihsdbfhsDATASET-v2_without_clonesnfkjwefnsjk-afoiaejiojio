//GEMINI-pro DATASET v1.0 Category: Building a FTP Client ; Style: configurable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <netdb.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>

#define DEFAULT_PORT 21
#define DEFAULT_BUFFER_SIZE 1024

typedef struct {
    char *host;
    int port;
    char *username;
    char *password;
} ftp_config_t;

void print_usage() {
    printf("Usage: ftp_client [OPTIONS] COMMAND\n");
    printf("Options:\n");
    printf("  -h, --host HOST        FTP server hostname or IP address\n");
    printf("  -p, --port PORT        FTP server port number (default: 21)\n");
    printf("  -u, --username USERNAME   FTP server username\n");
    printf("  -P, --password PASSWORD   FTP server password\n");
    printf("Commands:\n");
    printf("  ls                     List files in current directory\n");
    printf("  cd DIRECTORY           Change current directory\n");
    printf("  get FILE               Download a file\n");
    printf("  put FILE               Upload a file\n");
}

int main(int argc, char *argv[]) {
    ftp_config_t config;
    config.host = NULL;
    config.port = DEFAULT_PORT;
    config.username = NULL;
    config.password = NULL;

    int opt;
    while ((opt = getopt(argc, argv, "h:p:u:P:")) != -1) {
        switch (opt) {
            case 'h':
                config.host = optarg;
                break;
            case 'p':
                config.port = atoi(optarg);
                break;
            case 'u':
                config.username = optarg;
                break;
            case 'P':
                config.password = optarg;
                break;
            default:
                print_usage();
                exit(EXIT_FAILURE);
        }
    }

    if (config.host == NULL) {
        printf("Error: No FTP server host specified\n");
        print_usage();
        exit(EXIT_FAILURE);
    }

    if (config.username == NULL) {
        printf("Error: No FTP server username specified\n");
        print_usage();
        exit(EXIT_FAILURE);
    }

    if (config.password == NULL) {
        printf("Error: No FTP server password specified\n");
        print_usage();
        exit(EXIT_FAILURE);
    }

    int sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd == -1) {
        perror("socket");
        exit(EXIT_FAILURE);
    }

    struct sockaddr_in addr;
    addr.sin_family = AF_INET;
    addr.sin_port = htons(config.port);
    addr.sin_addr.s_addr = inet_addr(config.host);

    if (connect(sockfd, (struct sockaddr *)&addr, sizeof(addr)) == -1) {
        perror("connect");
        exit(EXIT_FAILURE);
    }

    char buffer[DEFAULT_BUFFER_SIZE];

    // Receive welcome message from FTP server
    recv(sockfd, buffer, DEFAULT_BUFFER_SIZE, 0);
    printf("%s", buffer);

    // Send username to FTP server
    snprintf(buffer, DEFAULT_BUFFER_SIZE, "USER %s\r\n", config.username);
    send(sockfd, buffer, strlen(buffer), 0);

    // Receive response from FTP server
    recv(sockfd, buffer, DEFAULT_BUFFER_SIZE, 0);
    printf("%s", buffer);

    // Send password to FTP server
    snprintf(buffer, DEFAULT_BUFFER_SIZE, "PASS %s\r\n", config.password);
    send(sockfd, buffer, strlen(buffer), 0);

    // Receive response from FTP server
    recv(sockfd, buffer, DEFAULT_BUFFER_SIZE, 0);
    printf("%s", buffer);

    // Execute FTP command
    if (argc > 1) {
        send(sockfd, argv[1], strlen(argv[1]), 0);
        send(sockfd, "\r\n", 2, 0);

        // Receive response from FTP server
        recv(sockfd, buffer, DEFAULT_BUFFER_SIZE, 0);
        printf("%s", buffer);
    }

    // Close FTP connection
    close(sockfd);

    return EXIT_SUCCESS;
}