//GEMINI-pro DATASET v1.0 Category: File system simulation ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>

#define PORT 8080
#define MAX_CLIENTS 10
#define MAX_FILES 100

struct client {
    int sockfd;
    char name[100];
    char files[MAX_FILES][100];
    int num_files;
};

struct file {
    char name[100];
    char content[1000];
    int size;
};

struct file_system {
    struct file files[MAX_FILES];
    int num_files;
};

struct file_system fs;

void init_file_system() {
    fs.num_files = 0;
}

void add_file(char *name, char *content, int size) {
    strcpy(fs.files[fs.num_files].name, name);
    strcpy(fs.files[fs.num_files].content, content);
    fs.files[fs.num_files].size = size;
    fs.num_files++;
}

void remove_file(char *name) {
    int i;
    for (i = 0; i < fs.num_files; i++) {
        if (strcmp(fs.files[i].name, name) == 0) {
            fs.num_files--;
            for (int j = i; j < fs.num_files; j++) {
                strcpy(fs.files[j].name, fs.files[j + 1].name);
                strcpy(fs.files[j].content, fs.files[j + 1].content);
                fs.files[j].size = fs.files[j + 1].size;
            }
            break;
        }
    }
}

void list_files() {
    int i;
    for (i = 0; i < fs.num_files; i++) {
        printf("%s (%d bytes)\n", fs.files[i].name, fs.files[i].size);
    }
}

void get_file(char *name, char *buffer) {
    int i;
    for (i = 0; i < fs.num_files; i++) {
        if (strcmp(fs.files[i].name, name) == 0) {
            strcpy(buffer, fs.files[i].content);
            break;
        }
    }
}

void put_file(char *name, char *content, int size) {
    int i;
    for (i = 0; i < fs.num_files; i++) {
        if (strcmp(fs.files[i].name, name) == 0) {
            strcpy(fs.files[i].content, content);
            fs.files[i].size = size;
            break;
        }
    }
    if (i == fs.num_files) {
        add_file(name, content, size);
    }
}

void handle_client(struct client *client) {
    char buffer[1024];
    int n;

    while ((n = read(client->sockfd, buffer, sizeof(buffer))) > 0) {
        buffer[n] = '\0';

        char *command = strtok(buffer, " ");
        char *args = strtok(NULL, " ");

        if (strcmp(command, "list") == 0) {
            list_files();
        } else if (strcmp(command, "get") == 0) {
            char buffer[1024];
            get_file(args, buffer);
            write(client->sockfd, buffer, sizeof(buffer));
        } else if (strcmp(command, "put") == 0) {
            char *content = strtok(NULL, " ");
            int size = atoi(strtok(NULL, " "));
            put_file(args, content, size);
        } else if (strcmp(command, "quit") == 0) {
            break;
        } else {
            write(client->sockfd, "Invalid command", sizeof("Invalid command"));
        }
    }

    close(client->sockfd);
}

int main() {
    int server_sockfd, client_sockfd, client_len;
    struct sockaddr_in server_addr, client_addr;

    server_sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (server_sockfd < 0) {
        perror("socket");
        exit(1);
    }

    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(PORT);

    if (bind(server_sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("bind");
        exit(1);
    }

    if (listen(server_sockfd, MAX_CLIENTS) < 0) {
        perror("listen");
        exit(1);
    }

    init_file_system();

    while (1) {
        client_len = sizeof(client_addr);
        client_sockfd = accept(server_sockfd, (struct sockaddr *)&client_addr, &client_len);
        if (client_sockfd < 0) {
            perror("accept");
            exit(1);
        }

        struct client client;
        client.sockfd = client_sockfd;

        handle_client(&client);
    }

    return 0;
}