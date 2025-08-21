//GEMINI-pro DATASET v1.0 Category: Building a XML Parser ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_TAGS 100
#define MAX_TAG_LEN 100
#define MAX_ATTR_LEN 100

typedef struct {
    char name[MAX_TAG_LEN];
    char attr[MAX_ATTR_LEN][MAX_ATTR_LEN];
    int num_attr;
} tag;

typedef struct {
    tag tags[MAX_TAGS];
    int num_tags;
} xml;

xml parse_xml(char *filename) {
    xml result;
    result.num_tags = 0;

    FILE *fp = fopen(filename, "r");
    if (fp == NULL) {
        fprintf(stderr, "Error: could not open file %s\n", filename);
        exit(1);
    }

    char line[1024];
    while (fgets(line, sizeof(line), fp) != NULL) {
        char *start = line;
        while (*start != '\0') {
            if (*start == '<') {
                char *end = start + 1;
                while (*end != '>' && *end != '\0') {
                    end++;
                }
                if (*end == '>') {
                    char *name = start + 1;
                    char *attr = name;
                    while (*attr != ' ' && *attr != '>') {
                        attr++;
                    }
                    *attr = '\0';

                    tag t;
                    strcpy(t.name, name);
                    t.num_attr = 0;

                    if (*attr == ' ') {
                        attr++;
                        while (*attr != '>' && *attr != '\0') {
                            char *attr_name = attr;
                            while (*attr != '=' && *attr != ' ' && *attr != '>') {
                                attr++;
                            }
                            *attr = '\0';

                            if (*attr == '=') {
                                attr++;
                                char *attr_value = attr;
                                while (*attr != ' ' && *attr != '>' && *attr != '\0') {
                                    attr++;
                                }
                                *attr = '\0';

                                strcpy(t.attr[t.num_attr], attr_value);
                                t.num_attr++;
                            }

                            if (*attr == ' ') {
                                attr++;
                            }
                        }
                    }

                    result.tags[result.num_tags] = t;
                    result.num_tags++;

                    start = end + 1;
                } else {
                    start++;
                }
            } else {
                start++;
            }
        }
    }

    fclose(fp);

    return result;
}

void print_xml(xml x) {
    for (int i = 0; i < x.num_tags; i++) {
        printf("<%s", x.tags[i].name);
        for (int j = 0; j < x.tags[i].num_attr; j++) {
            printf(" %s=\"%s\"", x.tags[i].attr[j], x.tags[i].attr[j]);
        }
        printf(">");
    }

    printf("\n");
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
        exit(1);
    }

    xml x = parse_xml(argv[1]);
    print_xml(x);

    return 0;
}