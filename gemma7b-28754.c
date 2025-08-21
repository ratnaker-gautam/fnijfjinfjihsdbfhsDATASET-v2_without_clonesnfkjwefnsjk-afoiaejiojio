//Gemma-7B DATASET v1.0 Category: Terminal Based Game ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>

#define MAX_CANDLES 20

typedef struct Candle {
  int lit;
  struct Candle* next;
} Candle;

Candle* createCandle(int lit) {
  Candle* candle = malloc(sizeof(Candle));
  candle->lit = lit;
  candle->next = NULL;
  return candle;
}

void burnCandle(Candle* candle) {
  candle->lit = 0;
  free(candle);
}

int main() {
  Candle* head = createCandle(1);
  head->next = createCandle(0);
  head->next->next = createCandle(1);
  head->next->next->next = createCandle(0);

  printf("Initial state:");
  for (Candle* candle = head; candle; candle = candle->next) {
    printf(" Candle %p: Lit? %d ", candle, candle->lit);
  }

  printf("\nCommand:");
  char command[MAX_CANDLES];
  scanf("%s", command);

  switch (command[0]) {
    case 'l':
      lightCandles(head);
      break;
    case 'b':
      burnCandles(head);
      break;
    default:
      printf("Invalid command.\n");
  }

  printf("\nFinal state:");
  for (Candle* candle = head; candle; candle = candle->next) {
    printf(" Candle %p: Lit? %d ", candle, candle->lit);
  }

  return 0;
}

void lightCandles(Candle* head) {
  for (Candle* candle = head; candle; candle = candle->next) {
    candle->lit = 1;
  }
}

void burnCandles(Candle* head) {
  for (Candle* candle = head; candle; candle = candle->next) {
    if (candle->lit) {
      burnCandle(candle);
    }
  }
}