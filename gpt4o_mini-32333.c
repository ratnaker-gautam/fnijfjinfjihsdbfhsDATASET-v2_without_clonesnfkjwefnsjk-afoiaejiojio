//GPT-4o-mini DATASET v1.0 Category: Building a FTP Client ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <netinet/in.h>

#define MAX_BUF_SIZE 1024
#define DEFAULT_PORT 21

// Function Prototypes
void error(const char *msg);
void ftp_connect(int *sock, const char *hostname, int port);
void ftp_login(int sock, const char *username, const char *password);
void ftp_upload(int sock, const char *local_file, const char *remote_file);
void ftp_download(int sock, const char *remote_file, const char *local_file);
void ftp_quit(int sock);
void readline(int sock, char *buffer);

int main(int argc, char *argv[]) {
    int sock;
    const char *hostname, *username, *password;
    const char *local_file, *remote_file;
    
    if (argc != 5) {
        fprintf(stderr, "Usage: %s <hostname> <username> <password> <local_file_to_upload>\n", argv[0]);
        exit(EXIT_FAILURE);
    }
    
    hostname = argv[1];
    username = argv[2];
    password = argv[3];
    local_file = argv[4];
    remote_file = "uploaded_file.txt"; // default remote file name for upload
    
    ftp_connect(&sock, hostname, DEFAULT_PORT);
    ftp_login(sock, username, password);
    ftp_upload(sock, local_file, remote_file);
    ftp_quit(sock);

    printf("File uploaded successfully to %s\n", remote_file);
    return 0;
}

void error(const char *msg) {
    perror(msg);
    exit(EXIT_FAILURE);
}

void ftp_connect(int *sock, const char *hostname, int port) {
    struct sockaddr_in server_addr;

    *sock = socket(AF_INET, SOCK_STREAM, 0);
    if (*sock < 0)
        error("ERROR opening socket");

    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(port);
    if (inet_pton(AF_INET, hostname, &server_addr.sin_addr) <= 0)
        error("Invalid address/ Address not supported");
    
    if (connect(*sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0)
        error("Connection Failed");

    printf("Connected to FTP server at %s:%d\n", hostname, port);
    char response[MAX_BUF_SIZE];
    readline(*sock, response);
    printf("Server: %s", response);
}

void readline(int sock, char *buffer) {
    int bytes_read = read(sock, buffer, MAX_BUF_SIZE - 1);
    if (bytes_read < 0)
        error("ERROR reading from socket");
    
    buffer[bytes_read] = '\0';
}

void ftp_login(int sock, const char *username, const char *password) {
    char command[MAX_BUF_SIZE];
    
    snprintf(command, sizeof(command), "USER %s\r\n", username);
    write(sock, command, strlen(command));
    
    char response[MAX_BUF_SIZE];
    readline(sock, response);
    printf("Server: %s", response);

    snprintf(command, sizeof(command), "PASS %s\r\n", password);
    write(sock, command, strlen(command));
    
    readline(sock, response);
    printf("Server: %s", response);
}

void ftp_upload(int sock, const char *local_file, const char *remote_file) {
    FILE *fp = fopen(local_file, "rb");
    if (!fp) {
        error("ERROR opening local file");
    }

    char command[MAX_BUF_SIZE];
    snprintf(command, sizeof(command), "STOR %s\r\n", remote_file);
    write(sock, command, strlen(command));
    
    char response[MAX_BUF_SIZE];
    readline(sock, response);
    printf("Server: %s", response);

    char buffer[MAX_BUF_SIZE];
    size_t bytes_read;
    while ((bytes_read = fread(buffer, sizeof(char), MAX_BUF_SIZE, fp)) > 0) {
        write(sock, buffer, bytes_read);
    }

    fclose(fp);
    
    readline(sock, response);
    printf("Server: %s", response);
}

void ftp_quit(int sock) {
    const char *quit_command = "QUIT\r\n";
    write(sock, quit_command, strlen(quit_command));
    
    char response[MAX_BUF_SIZE];
    readline(sock, response);
    printf("Server: %s", response);
    
    close(sock);
}