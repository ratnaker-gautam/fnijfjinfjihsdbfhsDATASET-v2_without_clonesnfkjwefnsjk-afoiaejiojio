//Falcon-180B DATASET v1.0 Category: Browser Plugin ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PLUGINS 10
#define MAX_NAME_LEN 50
#define MAX_CODE_LEN 1000

typedef struct {
    char name[MAX_NAME_LEN];
    char code[MAX_CODE_LEN];
} Plugin;

int num_plugins = 0;
Plugin plugins[MAX_PLUGINS];

void add_plugin(char* name, char* code) {
    if (num_plugins >= MAX_PLUGINS) {
        printf("Error: Too many plugins\n");
        return;
    }
    strcpy(plugins[num_plugins].name, name);
    strcpy(plugins[num_plugins].code, code);
    num_plugins++;
}

void execute_plugin(char* name) {
    int i;
    for (i = 0; i < num_plugins; i++) {
        if (strcmp(name, plugins[i].name) == 0) {
            printf("Executing plugin %s...\n", name);
            printf("%s", plugins[i].code);
            printf("\n");
            return;
        }
    }
    printf("Error: Plugin not found\n");
}

int main() {
    add_plugin("Hello World", "printf(\"Hello, World!\");");
    add_plugin("Fibonacci", "int main() {\n"
                            "    int n, t1 = 0, t2 = 1, nextTerm;\n"
                            "    printf(\"Enter the number of terms: \");\n"
                            "    scanf(\"%d\", &n);\n"
                            "    printf(\"Fibonacci Series up to %d terms:\n\", n);\n"
                            "    printf(\"0 1 \");\n"
                            "    nextTerm = 1;\n"
                            "    while(nextTerm <= n) {\n"
                            "        printf(\"%d \", nextTerm);\n"
                            "        t1 = t2;\n"
                            "        t2 = nextTerm;\n"
                            "        nextTerm = t1 + t2;\n"
                            "    }\n"
                            "    return 0;\n"
                            "}\n");
    int choice;
    while (1) {
        printf("1. Hello World\n"
              "2. Fibonacci\n"
              "3. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);
        switch (choice) {
            case 1:
                execute_plugin("Hello World");
                break;
            case 2:
                execute_plugin("Fibonacci");
                break;
            case 3:
                exit(0);
            default:
                printf("Error: Invalid choice\n");
        }
    }
    return 0;
}