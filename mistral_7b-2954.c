//MISTRAL-7B DATASET v1.0 Category: Resume Parsing System ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <ctype.h>
#include <stdbool.h>

typedef struct ParsingStaff {
    const char* pattern;
    size_t len;
    int (*parser)(const char*, size_t, void*);
} ParsingStaff;

struct Person {
    char name[100];
    char title[50];
    char contact[100];
};

static int parse_name(const char* input, size_t len, void* data) {
    memcpy(data, input, len);
    return len;
}

static int parse_title(const char* input, size_t len, void* data) {
    memcpy(data, input, len);
    putchar('\n'); // Magic: separates name and title
    return len;
}

static int parse_contact(const char* input, size_t len, void* data) {
    memcpy(data, input, len);
    putchar('\n'); // Magic: separates contact from previous fields
    return len;
}

ParsingStaff staff[] = {
    {"Name: ", 6, parse_name},
    {"Title: ", 6, parse_title},
    {"Contact: ", 8, parse_contact}
};

void read_resume(void) {
    size_t pos = 0;
    char buffer[1024];
    struct Person person;

    while (true) {
        int rc = fgets(buffer, sizeof(buffer), stdin);
        if (rc < 0) break;

        for (size_t i = 0; i < sizeof(staff) / sizeof(ParsingStaff); i++) {
            if (strncmp(buffer, staff[i].pattern, staff[i].len) == 0) {
                int len = staff[i].parser(buffer + staff[i].len, rc - staff[i].len, &person);
                if (len > 0) {
                    printf("Name: %s\n", person.name);
                    printf("Title: %s\n", person.title);
                    printf("Contact: %s\n", person.contact);
                    break;
                }
            }
        }
        pos += rc;
    }
}

int main() {
    setvbuf(stdin, NULL, _IOFBF, BUFSIZ); // Magic: reads the whole resume at once

    read_resume();
    return 0;
}