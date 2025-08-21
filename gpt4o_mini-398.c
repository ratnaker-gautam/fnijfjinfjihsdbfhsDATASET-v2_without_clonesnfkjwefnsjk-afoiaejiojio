//GPT-4o-mini DATASET v1.0 Category: Building a FTP Client ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <netinet/in.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <stdbool.h>

#define PORT 21
#define BUFFER_SIZE 1024

void connect_to_ftp_server(const char* server_ip, int* control_socket) {
    struct sockaddr_in server_address;
    *control_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (*control_socket < 0) {
        perror("Failed to create socket");
        exit(EXIT_FAILURE);
    }

    server_address.sin_family = AF_INET;
    server_address.sin_port = htons(PORT);
    inet_pton(AF_INET, server_ip, &server_address.sin_addr);

    if (connect(*control_socket, (struct sockaddr*)&server_address, sizeof(server_address)) < 0) {
        perror("Failed to connect to server");
        exit(EXIT_FAILURE);
    }

    char response[BUFFER_SIZE];
    read(*control_socket, response, sizeof(response));
    printf("Server: %s", response);
}

void login_to_ftp_server(int control_socket, const char* username, const char* password) {
    char command[BUFFER_SIZE];

    sprintf(command, "USER %s\r\n", username);
    write(control_socket, command, strlen(command));
    char response[BUFFER_SIZE];
    read(control_socket, response, sizeof(response));
    printf("Server: %s", response);

    sprintf(command, "PASS %s\r\n", password);
    write(control_socket, command, strlen(command));
    read(control_socket, response, sizeof(response));
    printf("Server: %s", response);
}

void list_files(int control_socket) {
    write(control_socket, "PASV\r\n", 6);
    char response[BUFFER_SIZE];
    read(control_socket, response, sizeof(response));
    printf("Server: %s", response);

    // Extracting port for data connection from the PASV response
    char *ip_address_str = strtok(response, "(") + 1;
    char *ip_address = strtok(ip_address_str, ")");
    char *port_parts = strtok(NULL, "(");
    
    int p1 = atoi(strtok(port_parts, ","));
    int p2 = atoi(strtok(NULL, ","));
    int data_port = (p1 * 256) + p2;

    int data_socket = socket(AF_INET, SOCK_STREAM, 0);
    struct sockaddr_in data_address;
    data_address.sin_family = AF_INET;
    data_address.sin_port = htons(data_port);
    inet_pton(AF_INET, ip_address, &data_address.sin_addr);

    if (connect(data_socket, (struct sockaddr*)&data_address, sizeof(data_address)) < 0) {
        perror("Failed to connect to data socket");
        exit(EXIT_FAILURE);
    }

    write(control_socket, "LIST\r\n", 6);
    read(control_socket, response, sizeof(response));
    printf("Server: %s", response);

    char file_list[BUFFER_SIZE];
    int bytes_received;
    while ((bytes_received = read(data_socket, file_list, sizeof(file_list) - 1)) > 0) {
        file_list[bytes_received] = '\0';
        printf("%s", file_list);
    }
    
    close(data_socket);
    read(control_socket, response, sizeof(response));
    printf("Server: %s", response);
}

void disconnect_from_server(int control_socket) {
    write(control_socket, "QUIT\r\n", 6);
    char response[BUFFER_SIZE];
    read(control_socket, response, sizeof(response));
    printf("Server: %s", response);
    
    close(control_socket);
}

int main() {
    const char* server_ip = "127.0.0.1"; // Replace with FTP server IP
    const char* username = "your_username"; // Replace with FTP username
    const char* password = "your_password"; // Replace with FTP password

    int control_socket;
    
    connect_to_ftp_server(server_ip, &control_socket);
    
    login_to_ftp_server(control_socket, username, password);
    
    list_files(control_socket);

    disconnect_from_server(control_socket);

    return 0;
}