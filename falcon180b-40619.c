//Falcon-180B DATASET v1.0 Category: HTML beautifier ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1024
#define MAX_NUM_TAGS 100

typedef struct tag_t {
    char name[MAX_LINE_LENGTH];
    char value[MAX_LINE_LENGTH];
    int is_open;
} tag_t;

typedef struct {
    tag_t tags[MAX_NUM_TAGS];
    int num_tags;
} parser_t;

void init_parser(parser_t* parser) {
    parser->num_tags = 0;
}

void add_tag(parser_t* parser, char* name, char* value, int is_open) {
    if (parser->num_tags >= MAX_NUM_TAGS) {
        printf("Error: Maximum number of tags reached\n");
        exit(1);
    }

    strcpy(parser->tags[parser->num_tags].name, name);
    strcpy(parser->tags[parser->num_tags].value, value);
    parser->tags[parser->num_tags].is_open = is_open;

    parser->num_tags++;
}

void close_tag(parser_t* parser, char* name) {
    for (int i = 0; i < parser->num_tags; i++) {
        if (strcmp(parser->tags[i].name, name) == 0 && parser->tags[i].is_open) {
            parser->tags[i].is_open = 0;
            break;
        }
    }
}

void print_tags(parser_t* parser) {
    for (int i = 0; i < parser->num_tags; i++) {
        if (parser->tags[i].is_open) {
            printf("<%s>", parser->tags[i].name);
        } else {
            printf("</%s>", parser->tags[i].name);
        }
    }
}

int main() {
    char input_line[MAX_LINE_LENGTH];
    parser_t parser;

    init_parser(&parser);

    while (fgets(input_line, MAX_LINE_LENGTH, stdin)!= NULL) {
        char* token = strtok(input_line, " ");

        while (token!= NULL) {
            if (strcmp(token, "<") == 0) {
                char* tag_name = strtok(NULL, " ");
                char* tag_value = strtok(NULL, " ");

                if (tag_name == NULL || tag_value == NULL) {
                    printf("Error: Invalid tag\n");
                    exit(1);
                }

                add_tag(&parser, tag_name, tag_value, 1);
            } else if (strcmp(token, "</") == 0) {
                char* tag_name = strtok(NULL, " ");

                if (tag_name == NULL) {
                    printf("Error: Invalid tag\n");
                    exit(1);
                }

                close_tag(&parser, tag_name);
            } else if (strcmp(token, "&") == 0) {
                char* entity_name = strtok(NULL, ";");

                if (entity_name == NULL) {
                    printf("Error: Invalid entity\n");
                    exit(1);
                }

                printf("&%s;", entity_name);
            } else {
                printf("%s", token);
            }

            token = strtok(NULL, " ");
        }

        print_tags(&parser);
        printf("\n");
    }

    return 0;
}