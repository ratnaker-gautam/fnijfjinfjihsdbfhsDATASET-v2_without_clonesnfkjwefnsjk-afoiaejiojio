//MISTRAL-7B DATASET v1.0 Category: Resume Parsing System ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <errno.h>
#include <stdint.h>

typedef struct {
    char name[100];
    uint32_t id;
    float salary;
} Employee;

typedef struct {
    char tag[3];
    union {
        Employee emp;
        struct {
            char name[100];
            uint32_t id;
            int age;
            float salary;
        } student;
    };
} Resume;

int is_valid_resume(const char *path) {
    int fd = open(path, O_RDONLY);
    if (fd < 0) {
        perror("Error opening file");
        return 0;
    }

    char header[3] = "RE\0";
    ssize_t nread = read(fd, header, sizeof(header));
    if (nread != sizeof(header) || strncmp(header, "RE\0", sizeof(header)) != 0) {
        close(fd);
        return 0;
    }

    Resume r;
    ssize_t nread_r = read(fd, &r, sizeof(Resume));
    if (nread_r != sizeof(Resume)) {
        close(fd);
        return 0;
    }

    if (strncmp(r.tag, "EM\0", sizeof(r.tag)) == 0) {
        close(fd);
        return 1;
    }

    close(fd);
    return 0;
}

void parse_employee(const Resume *r) {
    printf("Name: %s\n", r->emp.name);
    printf("ID: %u\n", r->emp.id);
    printf("Salary: %.2f\n", r->emp.salary);
}

void parse_student(const Resume *r) {
    printf("Name: %s\n", r->student.name);
    printf("ID: %u\n", r->student.id);
    printf("Age: %d\n", r->student.age);
    printf("Salary: %.2f\n", r->student.salary);
}

void parse_resume(const char *path) {
    if (!is_valid_resume(path)) {
        fprintf(stderr, "Invalid resume file\n");
        return;
    }

    int fd = open(path, O_RDONLY);
    Resume r;
    ssize_t nread = read(fd, &r, sizeof(Resume));
    if (nread != sizeof(Resume)) {
        perror("Error reading resume");
        return;
    }

    if (strncmp(r.tag, "EM\0", sizeof(r.tag)) == 0) {
        parse_employee(&r);
    } else {
        parse_student(&r);
    }

    close(fd);
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <resume file>\n", argv[0]);
        return 1;
    }

    struct stat st;
    if (stat(argv[1], &st) < 0) {
        perror("Error getting file info");
        return 1;
    }

    if (S_ISDIR(st.st_mode)) {
        fprintf(stderr, "%s is a directory\n", argv[1]);
        return 1;
    }

    parse_resume(argv[1]);

    return 0;
}