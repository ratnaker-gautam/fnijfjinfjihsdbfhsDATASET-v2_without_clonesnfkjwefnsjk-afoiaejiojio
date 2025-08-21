//Falcon-180B DATASET v1.0 Category: System boot optimizer ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_COMMAND_LENGTH 1024

typedef struct {
    char name[MAX_COMMAND_LENGTH];
    char path[MAX_COMMAND_LENGTH];
} program_t;

program_t programs[100];
int num_programs = 0;

void add_program(char *name, char *path) {
    strcpy(programs[num_programs].name, name);
    strcpy(programs[num_programs].path, path);
    num_programs++;
}

int main() {
    char input[MAX_COMMAND_LENGTH];
    char *token;
    int i;

    // Add default programs
    add_program("ls", "/bin/ls");
    add_program("cd", "/bin/cd");
    add_program("mkdir", "/bin/mkdir");

    // Read input
    printf("Enter commands to optimize boot process:\n");
    while (fgets(input, MAX_COMMAND_LENGTH, stdin)) {
        token = strtok(input, " ");
        while (token!= NULL) {
            for (i = 0; i < num_programs; i++) {
                if (strcmp(token, programs[i].name) == 0) {
                    printf("Program '%s' already added.\n", token);
                    break;
                }
            }
            if (i == num_programs) {
                add_program(token, "");
            }
            token = strtok(NULL, " ");
        }
    }

    // Optimize boot process
    printf("Optimizing boot process...\n");
    for (i = 0; i < num_programs; i++) {
        if (strcmp(programs[i].path, "")!= 0) {
            system(programs[i].path);
        }
    }

    return 0;
}