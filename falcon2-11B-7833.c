//Falcon2-11B DATASET v1.0 Category: Simple Web Server ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <netdb.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>

#define PORT 8080
#define MAXLINE 4096
#define MAXCLIENTS 5

struct client_info {
    int sockfd;
    char client_name[MAXLINE];
    char request[MAXLINE];
    char response[MAXLINE];
};

struct client_info clients[MAXCLIENTS];

int client_connections = 0;

void handle_client(int client_sock) {
    struct sockaddr_in client_addr;
    socklen_t client_addr_size = sizeof(struct sockaddr_in);
    
    char client_name[MAXLINE];
    char request[MAXLINE];
    char response[MAXLINE];
    
    while (1) {
        memset(client_name, 0, sizeof(client_name));
        memset(request, 0, sizeof(request));
        memset(response, 0, sizeof(response));
        bzero(clients[client_connections].request, MAXLINE);
        bzero(clients[client_connections].response, MAXLINE);
        
        read(client_sock, client_name, MAXLINE);
        read(client_sock, request, MAXLINE);
        
        if (strstr(request, "GET /")!= NULL) {
            char *file_name = strtok(request, " ");
            char *file_extension = strtok(NULL, " ");
            
            if (file_name!= NULL && file_extension!= NULL) {
                FILE *file = fopen(file_name, "r");
                
                if (file!= NULL) {
                    fseek(file, 0, SEEK_END);
                    long file_size = ftell(file);
                    rewind(file);
                    
                    char file_content[file_size + 1];
                    fread(file_content, sizeof(char), file_size, file);
                    file_content[file_size] = '\0';
                    
                    write(client_sock, file_content, file_size);
                } else {
                    write(client_sock, "File not found.", MAXLINE);
                }
                
                fclose(file);
            } else {
                write(client_sock, "Invalid request.", MAXLINE);
            }
        }
        
        write(client_sock, response, MAXLINE);
        
        if (strcmp(request, "quit") == 0) {
            write(client_sock, "Goodbye.", MAXLINE);
            close(client_sock);
            client_connections--;
        }
    }
}

int main() {
    int server_sock, new_sock, client_addrlen, i;
    struct sockaddr_in server_addr, client_addr;
    char buffer[MAXLINE];
    
    server_sock = socket(AF_INET, SOCK_STREAM, 0);
    
    if (server_sock < 0) {
        perror("socket failed");
        exit(EXIT_FAILURE);
    }
    
    memset(&server_addr, 0, sizeof(struct sockaddr_in));
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(PORT);
    
    if (bind(server_sock, (struct sockaddr*)&server_addr, sizeof(struct sockaddr_in)) < 0) {
        perror("bind failed");
        exit(EXIT_FAILURE);
    }
    
    if (listen(server_sock, MAXCLIENTS) < 0) {
        perror("listen");
        exit(EXIT_FAILURE);
    }
    
    while (1) {
        client_addrlen = sizeof(struct sockaddr_in);
        new_sock = accept(server_sock, (struct sockaddr*)&client_addr, &client_addrlen);
        
        if (new_sock < 0) {
            perror("accept");
            exit(EXIT_FAILURE);
        }
        
        client_connections++;
        
        handle_client(new_sock);
        
        close(new_sock);
        client_connections--;
    }
    
    return 0;
}