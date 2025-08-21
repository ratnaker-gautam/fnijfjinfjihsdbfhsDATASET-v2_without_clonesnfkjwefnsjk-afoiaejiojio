//Falcon-180B DATASET v1.0 Category: Metadata Extractor ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    char *name;
    int line;
    int col;
} Variable;

int main(int argc, char *argv[]) {
    FILE *fp;
    char line[1024];
    char *ptr;
    int lineno = 0;
    int found = 0;
    Variable vars[100];
    int num_vars = 0;

    if (argc!= 3) {
        printf("Usage: %s <input_file> <output_file>\n", argv[0]);
        return 1;
    }

    fp = fopen(argv[1], "r");
    if (fp == NULL) {
        printf("Error opening input file.\n");
        return 1;
    }

    sprintf(line, "#include <stdio.h>\n#include <stdlib.h>\n#include <string.h>\n\n");
    fwrite(line, strlen(line), 1, fp);

    while (fgets(line, sizeof(line), fp)!= NULL) {
        lineno++;
        ptr = strtok(line, " \t\r\n");
        while (ptr!= NULL) {
            if (strcmp(ptr, "int") == 0 || strcmp(ptr, "float") == 0 || strcmp(ptr, "double") == 0 || strcmp(ptr, "char") == 0) {
                vars[num_vars].name = strdup(ptr);
                vars[num_vars].line = lineno;
                vars[num_vars].col = 0;
                num_vars++;
            }
            ptr = strtok(NULL, " \t\r\n");
        }
    }

    fclose(fp);

    fp = fopen(argv[2], "w");
    if (fp == NULL) {
        printf("Error opening output file.\n");
        return 1;
    }

    fprintf(fp, "{\n");
    for (int i = 0; i < num_vars; i++) {
        fprintf(fp, "    \"%s\": {\"line\": %d, \"col\": 0},\n", vars[i].name, vars[i].line);
    }
    fprintf(fp, "}\n");

    fclose(fp);

    return 0;
}