//Falcon2-11B DATASET v1.0 Category: Building a CSV Reader ; Style: grateful
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

typedef struct row {
    char* name;
    char* age;
    char* gender;
} Row;

int read_csv(const char* filename, Row* rows, int max_rows) {
    FILE* file = fopen(filename, "r");
    if (file == NULL) {
        fprintf(stderr, "Error opening file: %s\n", filename);
        return 1;
    }

    char line[256];
    int count = 0;
    while (fgets(line, sizeof(line), file)!= NULL) {
        if (count < max_rows) {
            Row row;
            char* name = strtok(line, ",");
            char* age = strtok(NULL, ",");
            char* gender = strtok(NULL, ",");
            row.name = name;
            row.age = age;
            row.gender = gender;
            rows[count] = row;
            count++;
        } else {
            break;
        }
    }

    fclose(file);
    return count;
}

int main(int argc, char* argv[]) {
    if (argc!= 2) {
        fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    Row rows[100];
    int count = read_csv(argv[1], rows, 100);
    if (count == 0) {
        fprintf(stderr, "No data in file\n");
        return 1;
    }

    printf("Name,Age,Gender\n");
    for (int i = 0; i < count; i++) {
        printf("%s,%s,%s\n", rows[i].name, rows[i].age, rows[i].gender);
    }

    return 0;
}