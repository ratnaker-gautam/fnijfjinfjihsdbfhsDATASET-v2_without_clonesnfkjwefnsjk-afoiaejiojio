//Falcon-180B DATASET v1.0 Category: Resume Parsing System ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_SIZE 1024
#define MAX_FIELD_SIZE 64

typedef struct {
    char name[MAX_FIELD_SIZE];
    char address[MAX_FIELD_SIZE];
    char phone[MAX_FIELD_SIZE];
    char email[MAX_FIELD_SIZE];
} contact_info;

void parse_line(char *line, contact_info *info) {
    char *delim = ",;";
    char *token = strtok(line, delim);
    while (token!= NULL) {
        if (strncmp(token, "name", strlen("name")) == 0) {
            strncpy(info->name, token + strlen("name"), MAX_FIELD_SIZE - 1);
        } else if (strncmp(token, "address", strlen("address")) == 0) {
            strncpy(info->address, token + strlen("address"), MAX_FIELD_SIZE - 1);
        } else if (strncmp(token, "phone", strlen("phone")) == 0) {
            strncpy(info->phone, token + strlen("phone"), MAX_FIELD_SIZE - 1);
        } else if (strncmp(token, "email", strlen("email")) == 0) {
            strncpy(info->email, token + strlen("email"), MAX_FIELD_SIZE - 1);
        }
        token = strtok(NULL, delim);
    }
}

int main(int argc, char **argv) {
    FILE *file;
    char line[MAX_LINE_SIZE];
    contact_info info;
    if (argc < 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        exit(1);
    }
    file = fopen(argv[1], "r");
    if (file == NULL) {
        printf("Error opening file %s\n", argv[1]);
        exit(1);
    }
    while (fgets(line, MAX_LINE_SIZE, file)!= NULL) {
        if (strlen(line) > 0 && line[0]!= '#') {
            parse_line(line, &info);
            printf("Name: %s\n", info.name);
            printf("Address: %s\n", info.address);
            printf("Phone: %s\n", info.phone);
            printf("Email: %s\n\n", info.email);
        }
    }
    fclose(file);
    return 0;
}