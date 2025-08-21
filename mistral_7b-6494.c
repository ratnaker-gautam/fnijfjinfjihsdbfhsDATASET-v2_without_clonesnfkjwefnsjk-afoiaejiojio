//MISTRAL-7B DATASET v1.0 Category: Resume Parsing System ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

typedef struct {
    char name[50];
    char position[50];
    char company[50];
    int years_experience;
} Entry;

int main(int argc, char **argv) {
    FILE *fp;
    Entry entry;
    char line[100];
    int state = 0; // 0: name, 1: position, 2: company, 3: experience

    if (argc != 2) {
        printf("Usage: %s <resume.txt>\n", argv[0]);
        return 1;
    }

    fp = fopen(argv[1], "r");
    if (fp == NULL) {
        perror("Error opening file");
        return 1;
    }

    while (fgets(line, sizeof(line), fp)) {
        int len = strlen(line);
        if (len > 0 && isspace(line[len - 1])) line[--len] = '\0';

        for (int i = 0; i < len; i++) line[i] = tolower(line[i]);

        for (int i = 0; i < len; i++) {
            switch (state) {
                case 0:
                    if (line[i] >= 'a' && line[i] <= 'z') {
                        entry.name[i] = line[i];
                        entry.name[i + 1] = '\0';
                        i++;
                    }
                    break;
                case 1:
                    if (line[i] == ':') {
                        entry.position[strlen(entry.position)] = '\0';
                        state++;
                    } else {
                        entry.position[i] = line[i];
                        entry.position[i + 1] = '\0';
                        i++;
                    }
                    break;
                case 2:
                    if (line[i] == ',') {
                        entry.company[strlen(entry.company)] = '\0';
                        state++;
                        i++;
                    } else {
                        entry.company[i] = line[i];
                        entry.company[i + 1] = '\0';
                        i++;
                    }
                    break;
                case 3:
                    if (isdigit(line[i])) {
                        entry.years_experience = entry.years_experience * 10 + line[i] - '0';
                    } else if (line[i] == '.') {
                        entry.years_experience = entry.years_experience * 100 + atoi(&line[i + 1]);
                        state = 0;
                    }
                    break;
            }
        }

        printf("%s - %s - %s - %d years\n", entry.name, entry.position, entry.company, entry.years_experience);
        memset(&entry, 0, sizeof(entry));
    }

    fclose(fp);
    return 0;
}