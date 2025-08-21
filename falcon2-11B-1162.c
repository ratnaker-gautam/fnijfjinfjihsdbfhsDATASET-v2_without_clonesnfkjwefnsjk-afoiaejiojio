//Falcon2-11B DATASET v1.0 Category: Data mining ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    int column_num;
    char* column_name;
} ColumnInfo;

int main(int argc, char* argv[]) {
    if (argc < 2) {
        fprintf(stderr, "Usage: %s <input_file>\n", argv[0]);
        return 1;
    }

    FILE* file = fopen(argv[1], "r");
    if (file == NULL) {
        fprintf(stderr, "Error opening input file\n");
        return 1;
    }

    ColumnInfo* columns = malloc(argc * sizeof(ColumnInfo));
    int num_columns = 0;

    char* line = NULL;
    size_t len = 0;
    ssize_t read;

    while ((read = getline(&line, &len, file))!= -1) {
        char* token = strtok(line, ",");
        while (token!= NULL) {
            char* column_name = strtok(NULL, ",");
            int column_num = num_columns;

            for (int i = 0; i < num_columns; i++) {
                if (strcmp(column_name, columns[i].column_name) == 0) {
                    column_num = i;
                    break;
                }
            }

            if (column_num == num_columns) {
                columns[num_columns].column_num = column_num;
                columns[num_columns].column_name = strdup(column_name);
                num_columns++;
            }

            token = strtok(NULL, ",");
        }

        free(line);
    }

    fclose(file);

    int num_unique_values = 0;
    for (int i = 0; i < num_columns; i++) {
        int num_values = 0;
        char* values[256];
        char* value = NULL;

        for (int j = 0; j < num_columns; j++) {
            value = strtok(columns[j].column_name, ",");
            while (value!= NULL) {
                values[num_values++] = strdup(value);
                value = strtok(NULL, ",");
            }
        }

        for (int j = 0; j < num_values; j++) {
            if (strcmp(values[j], values[j+1])!= 0) {
                num_unique_values++;
            }
        }

        free(values[0]);
        for (int k = 1; k < num_values; k++) {
            free(values[k]);
        }
    }

    printf("Total number of unique values: %d\n", num_unique_values);

    free(columns);

    return 0;
}