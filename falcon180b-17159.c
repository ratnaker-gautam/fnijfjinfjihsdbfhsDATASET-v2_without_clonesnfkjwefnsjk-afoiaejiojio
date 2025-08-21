//Falcon-180B DATASET v1.0 Category: Building a IMAP Client ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_COMMAND_LENGTH 1024
#define MAX_USERNAME_LENGTH 64
#define MAX_PASSWORD_LENGTH 64
#define MAX_SERVER_LENGTH 256
#define MAX_PORT_LENGTH 16
#define MAX_FOLDER_LENGTH 1024

typedef struct {
    char username[MAX_USERNAME_LENGTH];
    char password[MAX_PASSWORD_LENGTH];
    char server[MAX_SERVER_LENGTH];
    char port[MAX_PORT_LENGTH];
    char folder[MAX_FOLDER_LENGTH];
} Config;

void read_config(Config* config, FILE* file) {
    char line[MAX_COMMAND_LENGTH];
    char* token;

    while (fgets(line, MAX_COMMAND_LENGTH, file)!= NULL) {
        token = strtok(line, " ");
        if (token!= NULL) {
            if (strcmp(token, "username") == 0) {
                strcpy(config->username, strtok(NULL, " "));
            } else if (strcmp(token, "password") == 0) {
                strcpy(config->password, strtok(NULL, " "));
            } else if (strcmp(token, "server") == 0) {
                strcpy(config->server, strtok(NULL, " "));
            } else if (strcmp(token, "port") == 0) {
                strcpy(config->port, strtok(NULL, " "));
            } else if (strcmp(token, "folder") == 0) {
                strcpy(config->folder, strtok(NULL, " "));
            }
        }
    }
}

int main() {
    Config config;
    FILE* config_file;
    char command[MAX_COMMAND_LENGTH];
    char* token;

    config_file = fopen("config.txt", "r");
    if (config_file == NULL) {
        printf("Error: Unable to open config file.\n");
        return 1;
    }

    read_config(&config, config_file);
    fclose(config_file);

    printf("Connecting to IMAP server...\n");
    sprintf(command, "telnet %s %s", config.server, config.port);
    system(command);

    printf("Logging in...\n");
    sprintf(command, "login %s %s", config.username, config.password);
    system(command);

    printf("Selecting inbox...\n");
    sprintf(command, "select inbox");
    system(command);

    printf("Listing messages...\n");
    sprintf(command, "list");
    system(command);

    return 0;
}