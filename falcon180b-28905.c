//Falcon-180B DATASET v1.0 Category: Building a CSV Reader ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    int id;
    char name[50];
    float grade;
} Student;

int main() {
    FILE *csv_file;
    csv_file = fopen("students.csv", "r");

    if (csv_file == NULL) {
        printf("Error opening file\n");
        return 1;
    }

    char line[1000];
    int row_count = 0;
    Student students[100];

    while (fgets(line, sizeof(line), csv_file)!= NULL) {
        row_count++;

        char *token = strtok(line, ",");
        int col_count = 0;

        while (token!= NULL) {
            switch (col_count) {
                case 0:
                    students[row_count - 1].id = atoi(token);
                    break;
                case 1:
                    strcpy(students[row_count - 1].name, token);
                    break;
                case 2:
                    students[row_count - 1].grade = atof(token);
                    break;
            }

            col_count++;
            token = strtok(NULL, ",");
        }
    }

    fclose(csv_file);

    printf("Student ID\tName\tGrade\n");
    for (int i = 0; i < row_count; i++) {
        printf("%d\t%s\t%.2f\n", students[i].id, students[i].name, students[i].grade);
    }

    return 0;
}