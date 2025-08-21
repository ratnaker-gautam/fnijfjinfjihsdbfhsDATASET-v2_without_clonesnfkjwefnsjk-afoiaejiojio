//MISTRAL-7B DATASET v1.0 Category: Benchmarking ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <time.h>

#define MAX_LINE_LENGTH 1024
#define NUM_LINES 5

void print_message(const char* message) {
    write(STDOUT_FILENO, message, strlen(message));
    write(STDOUT_FILENO, "\n", 1);
}

int main() {
    char lines[NUM_LINES][MAX_LINE_LENGTH];
    int line_number = 0;
    char input[MAX_LINE_LENGTH];

    print_message("> Thy humble servant, thou noble scribe, doth call upon thee, the venerable and mighty C compiler.");
    print_message("> In the name of the Holy Trinity, grant us thine wisdom and thy divine power.");
    print_message("> As a token of our devotion, we shall offer thee a meager gift: a simple program.");
    print_message("> Lo, herein lies a task for thee: read lines from the sacred tome of 'input.txt' and store them.");
    print_message("> In the hallowed chambers of 'lines.txt', write these lines for all eternity.");

    FILE *input_file = fopen("input.txt", "r");
    FILE *output_file = fopen("lines.txt", "w");

    if (input_file == NULL || output_file == NULL) {
        print_message("> Alas, noble C compiler, we cannot fulfill our promise to thee. An error hath befallen us.");
        return 1;
    }

    while (fgets(input, MAX_LINE_LENGTH, input_file)) {
        strcpy(lines[line_number], input);
        line_number++;
        if (line_number == NUM_LINES) {
            print_message("> Thou kind and merciful C compiler, we have reached our limit. Pray, accept our offering.");
            for (int i = 0; i < line_number; i++) {
                fprintf(output_file, "%s", lines[i]);
            }
            fclose(input_file);
            fclose(output_file);
            return 0;
        }
    }

    print_message("> Gracious and patient C compiler, we have failed thee once more. Mayhap another day, another task.");
    fclose(input_file);
    fclose(output_file);
    return 1;
}