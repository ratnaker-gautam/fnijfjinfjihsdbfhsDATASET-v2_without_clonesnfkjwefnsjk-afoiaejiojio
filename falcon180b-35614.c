//Falcon-180B DATASET v1.0 Category: Color Code Converter ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_COLOR_NAMES 10
#define MAX_COLOR_CODES 10

struct color_name {
    char *name;
    char *code;
};

struct color_name color_names[MAX_COLOR_NAMES] = {
    {"black", "\033[30m"},
    {"red", "\033[31m"},
    {"green", "\033[32m"},
    {"yellow", "\033[33m"},
    {"blue", "\033[34m"},
    {"magenta", "\033[35m"},
    {"cyan", "\033[36m"},
    {"white", "\033[37m"},
    {"bright_black", "\033[90m"},
    {"bright_red", "\033[91m"}
};

struct color_code {
    char *name;
    char *code;
};

struct color_code color_codes[MAX_COLOR_CODES] = {
    {"black", "\033[0;30m"},
    {"red", "\033[0;31m"},
    {"green", "\033[0;32m"},
    {"yellow", "\033[0;33m"},
    {"blue", "\033[0;34m"},
    {"magenta", "\033[0;35m"},
    {"cyan", "\033[0;36m"},
    {"white", "\033[0;37m"},
    {"bright_black", "\033[1;30m"},
    {"bright_red", "\033[1;31m"}
};

int main(int argc, char *argv[]) {
    int i, j;
    char input[MAX_COLOR_NAMES + MAX_COLOR_CODES + 1];
    char output[MAX_COLOR_NAMES + MAX_COLOR_CODES + 1];
    char *token;

    printf("Enter color names and/or codes separated by commas:\n");
    fgets(input, MAX_COLOR_NAMES + MAX_COLOR_CODES + 1, stdin);

    i = 0;
    while (i < MAX_COLOR_NAMES + MAX_COLOR_CODES && input[i]!= '\0') {
        token = strtok(input, ",");
        if (token!= NULL) {
            strcpy(output, token);
            for (j = 0; j < MAX_COLOR_NAMES; j++) {
                if (strcmp(output, color_names[j].name) == 0) {
                    strcpy(output, color_codes[j].code);
                    break;
                }
            }
            for (j = 0; j < MAX_COLOR_CODES; j++) {
                if (strcmp(output, color_codes[j].name) == 0) {
                    strcpy(output, color_names[j].code);
                    break;
                }
            }
            printf("%s\n", output);
        }
        i++;
    }

    return 0;
}