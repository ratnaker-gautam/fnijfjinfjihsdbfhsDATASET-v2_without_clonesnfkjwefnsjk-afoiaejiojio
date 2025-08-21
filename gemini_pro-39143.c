//GEMINI-pro DATASET v1.0 Category: Arithmetic ; Style: configurable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define BUFFSIZE 1024
#define NUMVARS 10

char *varnames[NUMVARS] = {"a", "b", "c", "d", "e", "f", "g", "h", "i", "j"};
int varvalues[NUMVARS] = {0};

int main() {
    char input[BUFFSIZE];
    char *ptr;
    int varindex;
    int value;

    while (1) {
        printf("> ");
        fgets(input, BUFFSIZE, stdin);

        ptr = strtok(input, " ");
        if (ptr == NULL) {
            continue;
        }

        if (strcmp(ptr, "exit") == 0) {
            break;
        } else if (strcmp(ptr, "set") == 0) {
            ptr = strtok(NULL, " ");
            if (ptr == NULL) {
                printf("Error: missing variable name\n");
                continue;
            }

            for (varindex = 0; varindex < NUMVARS; varindex++) {
                if (strcmp(ptr, varnames[varindex]) == 0) {
                    break;
                }
            }

            if (varindex == NUMVARS) {
                printf("Error: invalid variable name\n");
                continue;
            }

            ptr = strtok(NULL, " ");
            if (ptr == NULL) {
                printf("Error: missing value\n");
                continue;
            }

            value = atoi(ptr);
            varvalues[varindex] = value;
        } else if (strcmp(ptr, "print") == 0) {
            ptr = strtok(NULL, " ");
            if (ptr == NULL) {
                printf("Error: missing variable name\n");
                continue;
            }

            for (varindex = 0; varindex < NUMVARS; varindex++) {
                if (strcmp(ptr, varnames[varindex]) == 0) {
                    break;
                }
            }

            if (varindex == NUMVARS) {
                printf("Error: invalid variable name\n");
                continue;
            }

            printf("%s = %d\n", varnames[varindex], varvalues[varindex]);
        } else {
            printf("Error: unknown command\n");
        }
    }

    return 0;
}