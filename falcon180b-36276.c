//Falcon-180B DATASET v1.0 Category: Building a CSV Reader ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_SIZE 1024
#define MAX_FIELDS 100

typedef struct field {
    char *name;
    char *value;
} field_t;

typedef struct csv_parser {
    FILE *fp;
    char line[MAX_LINE_SIZE];
    int line_num;
    int num_fields;
    field_t fields[MAX_FIELDS];
} csv_parser_t;

void init_csv_parser(csv_parser_t *parser, FILE *fp) {
    parser->fp = fp;
    parser->line_num = 0;
    parser->num_fields = 0;
}

int read_line(csv_parser_t *parser) {
    if (fgets(parser->line, MAX_LINE_SIZE, parser->fp) == NULL) {
        return 0;
    }
    parser->line_num++;
    return 1;
}

int parse_fields(csv_parser_t *parser) {
    char *token = strtok(parser->line, ",");
    int i = 0;
    while (token!= NULL && i < MAX_FIELDS) {
        parser->fields[i].name = strdup(token);
        token = strtok(NULL, ",");
        parser->fields[i].value = strdup(token);
        i++;
    }
    parser->num_fields = i;
    return i;
}

void print_fields(csv_parser_t *parser) {
    int i;
    for (i = 0; i < parser->num_fields; i++) {
        printf("%s: %s\n", parser->fields[i].name, parser->fields[i].value);
    }
}

void free_csv_parser(csv_parser_t *parser) {
    int i;
    for (i = 0; i < parser->num_fields; i++) {
        free(parser->fields[i].name);
        free(parser->fields[i].value);
    }
}

int main() {
    FILE *fp;
    csv_parser_t parser;
    fp = fopen("data.csv", "r");
    if (fp == NULL) {
        printf("Error opening file.\n");
        return 1;
    }
    init_csv_parser(&parser, fp);
    while (read_line(&parser)) {
        parse_fields(&parser);
        print_fields(&parser);
    }
    free_csv_parser(&parser);
    fclose(fp);
    return 0;
}