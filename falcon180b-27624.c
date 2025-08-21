//Falcon-180B DATASET v1.0 Category: Temperature Converter ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define MAX_LINE_LENGTH 80
#define MAX_TOKENS 10
#define MAX_COMMAND_LENGTH 20

enum {
    CELSIUS,
    FAHRENHEIT
};

struct command {
    char *name;
    int (*function)(char **);
};

int celsius_to_fahrenheit(char **tokens) {
    double celsius = strtod(tokens[1], NULL);
    double fahrenheit = (celsius * 9.0 / 5.0) + 32.0;
    printf("%.2f°C is %.2f°F\n", celsius, fahrenheit);
    return 0;
}

int fahrenheit_to_celsius(char **tokens) {
    double fahrenheit = strtod(tokens[1], NULL);
    double celsius = (fahrenheit - 32.0) * 5.0 / 9.0;
    printf("%.2f°F is %.2f°C\n", fahrenheit, celsius);
    return 0;
}

int main() {
    FILE *input_file = stdin;
    char line[MAX_LINE_LENGTH];
    char *tokens[MAX_TOKENS];
    struct command commands[] = {
        {"celsius_to_fahrenheit", celsius_to_fahrenheit},
        {"fahrenheit_to_celsius", fahrenheit_to_celsius},
        {NULL, NULL}
    };

    while (fgets(line, MAX_LINE_LENGTH, input_file)!= NULL) {
        int num_tokens = 0;
        char *command = strtok(line, " ");
        while (command!= NULL && num_tokens < MAX_COMMAND_LENGTH) {
            tokens[num_tokens++] = command;
            command = strtok(NULL, " ");
        }
        if (num_tokens > 0 && tokens[0][0]!= '#') {
            struct command *found_command = NULL;
            for (int i = 0; commands[i].name!= NULL; i++) {
                if (strcmp(tokens[0], commands[i].name) == 0) {
                    found_command = &commands[i];
                    break;
                }
            }
            if (found_command!= NULL) {
                found_command->function(tokens);
            } else {
                printf("Invalid command: %s\n", tokens[0]);
            }
        }
    }

    return 0;
}