//Falcon2-11B DATASET v1.0 Category: Syntax parsing ; Style: surprised
#include <stdio.h>
#include <string.h>

void surprised_parse_syntax(char* input) {
    int syntax_error = 0;
    int line_number = 1;
    int character_number = 1;

    while (character_number < strlen(input)) {
        char current_char = input[character_number];

        if (current_char == '\n') {
            line_number++;
            character_number++;
            continue;
        }

        if (current_char == '\0') {
            syntax_error = 1;
            break;
        }

        if (current_char == '#') {
            while (character_number < strlen(input) && input[character_number]!= '\n') {
                character_number++;
            }
            character_number++;
            continue;
        }

        if (current_char == '*' && input[character_number + 1] == '/') {
            character_number++;
            while (character_number < strlen(input) && input[character_number]!= '\n') {
                character_number++;
            }
            character_number++;
            continue;
        }

        syntax_error = 1;
        break;
    }

    if (!syntax_error) {
        printf("Syntax is correct!\n");
    } else {
        printf("Syntax error at line %d, character %d\n", line_number, character_number);
    }
}

int main() {
    char input[] = "/* This is a comment */\nint main() {\n    printf(\"Hello, world!\");\n}";
    surprised_parse_syntax(input);
    return 0;
}