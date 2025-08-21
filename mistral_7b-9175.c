//MISTRAL-7B DATASET v1.0 Category: File handling ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <string.h>

typedef struct {
    char name[50];
    float a, b, c, result;
} student;

void read_file(char *filename) {
    FILE *file = fopen(filename, "r");
    student stu;
    int count = 0;

    if (file == NULL) {
        printf("Cannot open file %s\n", filename);
        exit(1);
    }

    while (fscanf(file, "%s %f %f %f", stu.name, &stu.a, &stu.b, &stu.c) != EOF) {
        stu.result = sqrt(pow(stu.a, 2) + pow(stu.b, 2) + pow(stu.c, 2));
        printf("Student: %s, Result: %f\n", stu.name, stu.result);
        count++;
    }

    fclose(file);
    printf("Total students: %d\n", count);
}

void write_file(char *filename, student stu) {
    FILE *file = fopen(filename, "a");

    if (file == NULL) {
        printf("Cannot open file %s\n", filename);
        exit(1);
    }

    fprintf(file, "%s %.2f %.2f %.2f %.2f\n", stu.name, stu.a, stu.b, stu.c, stu.result);
    fclose(file);
    printf("Data written to file %s\n", filename);
}

int main(int argc, char *argv[]) {
    if (argc != 3) {
        printf("Usage: %s <input_file> <output_file>\n", argv[0]);
        exit(1);
    }

    read_file(argv[1]);

    student new_student = {"New Student", 3.0, 4.0, 5.0};
    new_student.result = sqrt(pow(new_student.a, 2) + pow(new_student.b, 2) + pow(new_student.c, 2));
    write_file(argv[2], new_student);

    return 0;
}