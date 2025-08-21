//Falcon-180B DATASET v1.0 Category: Resume Parsing System ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1024
#define MAX_KEY_LENGTH 64
#define MAX_VALUE_LENGTH 1024

typedef struct {
    char key[MAX_KEY_LENGTH];
    char value[MAX_VALUE_LENGTH];
} KeyValuePair;

typedef struct {
    int num_pairs;
    KeyValuePair pairs[100];
} Resume;

void add_key_value_pair(Resume* r, char* key, char* value) {
    if (r->num_pairs >= 100) {
        printf("Error: Too many key-value pairs in resume.\n");
        exit(1);
    }

    strncpy(r->pairs[r->num_pairs].key, key, MAX_KEY_LENGTH);
    strncpy(r->pairs[r->num_pairs].value, value, MAX_VALUE_LENGTH);
    r->num_pairs++;
}

void print_resume(Resume* r) {
    printf("Name: %s\n", r->pairs[0].value);
    printf("Contact Info:\n");
    printf("  Phone: %s\n", r->pairs[1].value);
    printf("  Email: %s\n", r->pairs[2].value);
    printf("Education:\n");
    printf("  Degree: %s\n", r->pairs[3].value);
    printf("  Institution: %s\n", r->pairs[4].value);
    printf("  Graduation Date: %s\n", r->pairs[5].value);
    printf("Skills:\n");
    int i;
    for (i = 6; i < r->num_pairs; i++) {
        printf("  %s\n", r->pairs[i].value);
    }
}

int main() {
    char line[MAX_LINE_LENGTH];
    char* token;
    char* key;
    char* value;
    Resume r = {0};

    while (fgets(line, MAX_LINE_LENGTH, stdin)!= NULL) {
        token = strtok(line, ":");
        if (token == NULL) {
            printf("Error: Invalid input.\n");
            exit(1);
        }

        key = token;
        token = strtok(NULL, ":");
        if (token == NULL) {
            printf("Error: Invalid input.\n");
            exit(1);
        }

        value = token;
        add_key_value_pair(&r, key, value);
    }

    print_resume(&r);

    return 0;
}