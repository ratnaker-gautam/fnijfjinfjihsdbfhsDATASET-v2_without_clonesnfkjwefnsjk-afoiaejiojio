//Falcon-180B DATASET v1.0 Category: Resume Parsing System ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct resume_data {
    char name[50];
    char address[100];
    char phone[20];
    char email[50];
    int experience;
    int education;
};

void parse_resume(char* filename) {
    FILE* fp = fopen(filename, "r");
    if (fp == NULL) {
        printf("Error opening file\n");
        exit(1);
    }

    struct resume_data data;
    char line[100];
    while (fgets(line, 100, fp)!= NULL) {
        if (strstr(line, "Name:")!= NULL) {
            strcpy(data.name, line + 6);
        } else if (strstr(line, "Address:")!= NULL) {
            strcpy(data.address, line + 9);
        } else if (strstr(line, "Phone:")!= NULL) {
            strcpy(data.phone, line + 7);
        } else if (strstr(line, "Email:")!= NULL) {
            strcpy(data.email, line + 7);
        } else if (strstr(line, "Experience:")!= NULL) {
            data.experience = atoi(line + 11);
        } else if (strstr(line, "Education:")!= NULL) {
            data.education = atoi(line + 10);
        }
    }

    printf("Name: %s\n", data.name);
    printf("Address: %s\n", data.address);
    printf("Phone: %s\n", data.phone);
    printf("Email: %s\n", data.email);
    printf("Experience: %d years\n", data.experience);
    printf("Education: %d years\n", data.education);

    fclose(fp);
}

int main(int argc, char* argv[]) {
    if (argc!= 2) {
        printf("Usage: %s filename\n", argv[0]);
        exit(1);
    }

    parse_resume(argv[1]);

    return 0;
}