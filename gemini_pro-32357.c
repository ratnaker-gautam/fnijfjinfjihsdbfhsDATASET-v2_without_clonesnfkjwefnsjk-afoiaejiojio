//GEMINI-pro DATASET v1.0 Category: Resume Parsing System ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct resume {
    char *name;
    char *email;
    char *phone;
    char *skills[10];
    int num_skills;
};

struct resume *parse_resume(char *filename) {
    FILE *f = fopen(filename, "r");
    if (!f) {
        perror("fopen");
        return NULL;
    }

    struct resume *r = malloc(sizeof(struct resume));
    if (!r) {
        perror("malloc");
        fclose(f);
        return NULL;
    }

    char line[1024];
    while (fgets(line, 1024, f)) {
        if (strstr(line, "Name:")) {
            r->name = strdup(line + 6);
        } else if (strstr(line, "Email:")) {
            r->email = strdup(line + 7);
        } else if (strstr(line, "Phone:")) {
            r->phone = strdup(line + 7);
        } else if (strstr(line, "Skills:")) {
            char *skills = line + 8;
            char *skill;
            while ((skill = strtok(skills, ", ")) != NULL) {
                r->skills[r->num_skills++] = strdup(skill);
                skills = NULL;
            }
        }
    }

    fclose(f);
    return r;
}

void print_resume(struct resume *r) {
    printf("Name: %s\n", r->name);
    printf("Email: %s\n", r->email);
    printf("Phone: %s\n", r->phone);
    printf("Skills:\n");
    for (int i = 0; i < r->num_skills; i++) {
        printf(" - %s\n", r->skills[i]);
    }
}

int main(int argc, char **argv) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    struct resume *r = parse_resume(argv[1]);
    if (!r) {
        fprintf(stderr, "Error parsing resume\n");
        return 1;
    }

    print_resume(r);

    return 0;
}