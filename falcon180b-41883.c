//Falcon-180B DATASET v1.0 Category: System boot optimizer ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_COMMANDS 100

//structure to store command and its parameters
typedef struct command {
    char* name;
    char* parameters;
} Command;

//function to execute command
void execute_command(Command* cmd) {
    if(strcmp(cmd->name, "ls") == 0) {
        system(cmd->parameters);
    } else if(strcmp(cmd->name, "cd") == 0) {
        system(cmd->parameters);
    } else {
        printf("Invalid command\n");
    }
}

//function to read and parse commands from input file
void read_commands(char* filename, Command* commands) {
    FILE* fp = fopen(filename, "r");
    if(fp == NULL) {
        printf("Error opening file\n");
        exit(1);
    }

    int count = 0;
    char line[1024];
    while(fgets(line, sizeof(line), fp)!= NULL) {
        if(count >= MAX_COMMANDS) {
            printf("Too many commands\n");
            exit(1);
        }

        char* name = strtok(line, " ");
        char* params = strtok(NULL, " ");

        commands[count].name = name;
        commands[count].parameters = params;

        count++;
    }

    fclose(fp);
}

//function to execute commands in batch mode
void batch_mode(Command* commands, int num_commands) {
    char input_file[1024];
    printf("Enter input file name: ");
    scanf("%s", input_file);

    FILE* fp = fopen(input_file, "r");
    if(fp == NULL) {
        printf("Error opening file\n");
        exit(1);
    }

    char line[1024];
    while(fgets(line, sizeof(line), fp)!= NULL) {
        char* cmd_name = strtok(line, " ");
        char* cmd_params = strtok(NULL, " ");

        for(int i=0; i<num_commands; i++) {
            if(strcmp(cmd_name, commands[i].name) == 0) {
                execute_command(&commands[i]);
                break;
            }
        }
    }

    fclose(fp);
}

int main() {
    Command commands[MAX_COMMANDS];
    int num_commands = 0;

    //read commands from input file
    read_commands("commands.txt", commands);
    num_commands = sizeof(commands)/sizeof(Command);

    //execute commands in interactive mode
    char input[1024];
    while(1) {
        printf("> ");
        scanf("%s", input);

        for(int i=0; i<num_commands; i++) {
            if(strcmp(input, commands[i].name) == 0) {
                execute_command(&commands[i]);
                break;
            }
        }
    }

    return 0;
}