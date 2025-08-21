//GEMINI-pro DATASET v1.0 Category: Simple Web Server ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <time.h>
#include <dirent.h>

#define PORT 8080
#define MAX_BUFFER_SIZE 1024

typedef struct {
    char *name;
    char *content_type;
    char *content;
    size_t content_length;
} File;

File *load_file(const char *filepath) {
    FILE *file = fopen(filepath, "r");
    if (file == NULL) {
        return NULL;
    }

    fseek(file, 0, SEEK_END);
    size_t file_size = ftell(file);
    rewind(file);

    char *content = malloc(file_size + 1);
    if (content == NULL) {
        fclose(file);
        return NULL;
    }

    fread(content, 1, file_size, file);
    content[file_size] = '\0';

    fclose(file);

    char *content_type = NULL;
    if (strcmp(strrchr(filepath, '.'), ".html") == 0) {
        content_type = "text/html";
    } else if (strcmp(strrchr(filepath, '.'), ".css") == 0) {
        content_type = "text/css";
    } else if (strcmp(strrchr(filepath, '.'), ".js") == 0) {
        content_type = "text/javascript";
    } else if (strcmp(strrchr(filepath, '.'), ".png") == 0) {
        content_type = "image/png";
    } else if (strcmp(strrchr(filepath, '.'), ".jpg") == 0) {
        content_type = "image/jpeg";
    } else if (strcmp(strrchr(filepath, '.'), ".ico") == 0) {
        content_type = "image/ico";
    } else {
        content_type = "text/plain";
    }

    File *file_data = malloc(sizeof(File));
    if (file_data == NULL) {
        free(content);
        return NULL;
    }

    file_data->name = strdup(strrchr(filepath, '/') + 1);
    file_data->content_type = strdup(content_type);
    file_data->content = content;
    file_data->content_length = file_size;

    return file_data;
}

void free_file(File *file) {
    free(file->name);
    free(file->content_type);
    free(file->content);
    free(file);
}

void handle_request(int client_socket) {
    char *request = malloc(MAX_BUFFER_SIZE);
    if (request == NULL) {
        close(client_socket);
        return;
    }

    read(client_socket, request, MAX_BUFFER_SIZE - 1);
    request[MAX_BUFFER_SIZE - 1] = '\0';

    char *method = strtok(request, " ");
    char *path = strtok(NULL, " ");
    char *protocol = strtok(NULL, "\r\n");

    if (strcmp(method, "GET") != 0) {
        close(client_socket);
        free(request);
        return;
    }

    File *file = load_file(path);
    if (file == NULL) {
        close(client_socket);
        free(request);
        return;
    }

    char *response_line = malloc(strlen(protocol) + 12);
    if (response_line == NULL) {
        close(client_socket);
        free(request);
        free_file(file);
        return;
    }

    sprintf(response_line, "%s 200 OK\r\n", protocol);

    char *response_headers = malloc(strlen(file->content_type) + 20);
    if (response_headers == NULL) {
        close(client_socket);
        free(request);
        free_file(file);
        free(response_line);
        return;
    }

    sprintf(response_headers, "Content-Type: %s\r\nContent-Length: %zu\r\n\r\n", file->content_type, file->content_length);

    char *response = malloc(strlen(response_line) + strlen(response_headers) + file->content_length + 1);
    if (response == NULL) {
        close(client_socket);
        free(request);
        free_file(file);
        free(response_line);
        free(response_headers);
        return;
    }

    strcpy(response, response_line);
    strcat(response, response_headers);
    strcat(response, file->content);

    write(client_socket, response, strlen(response));

    close(client_socket);
    free(request);
    free_file(file);
    free(response_line);
    free(response_headers);
    free(response);
}

int main() {
    int server_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (server_socket == -1) {
        perror("socket");
        exit(1);
    }

    struct sockaddr_in server_address;
    memset(&server_address, 0, sizeof(server_address));
    server_address.sin_family = AF_INET;
    server_address.sin_addr.s_addr = INADDR_ANY;
    server_address.sin_port = htons(PORT);

    if (bind(server_socket, (struct sockaddr *) &server_address, sizeof(server_address)) == -1) {
        perror("bind");
        exit(1);
    }

    if (listen(server_socket, 5) == -1) {
        perror("listen");
        exit(1);
    }

    while (1) {
        struct sockaddr_in client_address;
        socklen_t client_address_length = sizeof(client_address);
        int client_socket = accept(server_socket, (struct sockaddr *) &client_address, &client_address_length);
        if (client_socket == -1) {
            perror("accept");
            continue;
        }

        handle_request(client_socket);
    }

    close(server_socket);

    return 0;
}