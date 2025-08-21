//GEMINI-pro DATASET v1.0 Category: Scientific Calculator Implementation ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <string.h>

#define MAX_HISTORY 10
typedef struct {
  char* expression;
  double result;
} HistoryEntry;

HistoryEntry history[MAX_HISTORY];
int historyIndex = 0;

void addHistory(char* expression, double result) {
  history[historyIndex].expression = expression;
  history[historyIndex].result = result;
  historyIndex = (historyIndex + 1) % MAX_HISTORY;
}

double calculate(char* expression) {
  double result = 0;
  char* token = strtok(expression, " ");
  while (token != NULL) {
    if (strcmp(token, "+") == 0) {
      result += atof(strtok(NULL, " "));
    } else if (strcmp(token, "-") == 0) {
      result -= atof(strtok(NULL, " "));
    } else if (strcmp(token, "*") == 0) {
      result *= atof(strtok(NULL, " "));
    } else if (strcmp(token, "/") == 0) {
      result /= atof(strtok(NULL, " "));
    } else if (strcmp(token, "sqrt") == 0) {
      result = sqrt(atof(strtok(NULL, " ")));
    } else if (strcmp(token, "pow") == 0) {
      double base = atof(strtok(NULL, " "));
      double exponent = atof(strtok(NULL, " "));
      result = pow(base, exponent);
    } else if (token[0] >= '0' && token[0] <= '9') {
      result = atof(token);
    } else {
      printf("Invalid expression: %s\n", expression);
      return NAN;
    }
    token = strtok(NULL, " ");
  }
  return result;
}

void printHistory() {
  printf("History:\n");
  for (int i = 0; i < MAX_HISTORY; i++) {
    int index = (historyIndex + i) % MAX_HISTORY;
    printf("%d: %s = %.2f\n", i + 1, history[index].expression, history[index].result);
  }
}

int main() {
  char* expression = NULL;
  size_t expressionSize = 0;
  while (getline(&expression, &expressionSize, stdin) != -1) {
    double result = calculate(expression);
    if (!isnan(result)) {
      printf("Result: %.2f\n", result);
      addHistory(expression, result);
    }
    printf("History:\n");
    printHistory();
  }
  free(expression);
  return 0;
}