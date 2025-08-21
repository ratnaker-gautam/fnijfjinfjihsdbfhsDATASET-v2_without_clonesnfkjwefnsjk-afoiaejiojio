//GEMINI-pro DATASET v1.0 Category: Syntax parsing ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1024

typedef struct {
  char *name;
  char *type;
  int size;
} Variable;

typedef struct {
  char *name;
  char *type;
  Variable *variables;
  int num_variables;
} Function;

typedef struct {
  Function *functions;
  int num_functions;
} Program;

Program *parse_program(char *filename) {
  FILE *file = fopen(filename, "r");
  if (file == NULL) {
    fprintf(stderr, "Error: could not open file '%s'\n", filename);
    return NULL;
  }

  Program *program = malloc(sizeof(Program));
  if (program == NULL) {
    fprintf(stderr, "Error: could not allocate memory for program\n");
    fclose(file);
    return NULL;
  }

  program->functions = NULL;
  program->num_functions = 0;

  char line[MAX_LINE_LENGTH];
  while (fgets(line, MAX_LINE_LENGTH, file) != NULL) {
    // Remove leading and trailing whitespace
    char *trimmed_line = strtok(line, " \t\n");

    // Ignore empty lines
    if (trimmed_line == NULL || strlen(trimmed_line) == 0) {
      continue;
    }

    // Check if the line is a function definition
    if (trimmed_line[0] == 'f') {
      Function *function = malloc(sizeof(Function));
      if (function == NULL) {
        fprintf(stderr, "Error: could not allocate memory for function\n");
        fclose(file);
        free(program);
        return NULL;
      }

      function->name = strtok(NULL, " \t\n");
      function->type = strtok(NULL, " \t\n");
      function->variables = NULL;
      function->num_variables = 0;

      // Parse the function's body
      while (fgets(line, MAX_LINE_LENGTH, file) != NULL) {
        trimmed_line = strtok(line, " \t\n");

        // Check if the line is the end of the function's body
        if (trimmed_line != NULL && strcmp(trimmed_line, "}") == 0) {
          break;
        }

        // Check if the line is a variable declaration
        if (trimmed_line != NULL && strcmp(trimmed_line, "v") == 0) {
          Variable *variable = malloc(sizeof(Variable));
          if (variable == NULL) {
            fprintf(stderr, "Error: could not allocate memory for variable\n");
            fclose(file);
            free(program);
            free(function);
            return NULL;
          }

          variable->name = strtok(NULL, " \t\n");
          variable->type = strtok(NULL, " \t\n");
          variable->size = atoi(strtok(NULL, " \t\n"));

          // Add the variable to the function's list of variables
          function->variables = realloc(
              function->variables,
              (function->num_variables + 1) * sizeof(Variable));
          if (function->variables == NULL) {
            fprintf(stderr, "Error: could not reallocate memory for function's variables\n");
            fclose(file);
            free(program);
            free(function);
            free(variable);
            return NULL;
          }

          function->variables[function->num_variables] = *variable;
          function->num_variables++;
        }
      }

      // Add the function to the program's list of functions
      program->functions = realloc(
          program->functions,
          (program->num_functions + 1) * sizeof(Function));
      if (program->functions == NULL) {
        fprintf(stderr, "Error: could not reallocate memory for program's functions\n");
        fclose(file);
        free(program);
        free(function);
        return NULL;
      }

      program->functions[program->num_functions] = *function;
      program->num_functions++;
    }
  }

  fclose(file);

  return program;
}

void print_program(Program *program) {
  for (int i = 0; i < program->num_functions; i++) {
    Function *function = &program->functions[i];

    printf("Function '%s' of type '%s':\n", function->name, function->type);

    for (int j = 0; j < function->num_variables; j++) {
      Variable *variable = &function->variables[j];

      printf("  Variable '%s' of type '%s' with size %d\n",
             variable->name,
             variable->type,
             variable->size);
    }

    printf("\n");
  }
}

int main(int argc, char **argv) {
  if (argc != 2) {
    fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
    return 1;
  }

  Program *program = parse_program(argv[1]);
  if (program == NULL) {
    return 1;
  }

  print_program(program);

  free(program);

  return 0;
}