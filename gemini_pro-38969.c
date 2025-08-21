//GEMINI-pro DATASET v1.0 Category: Bucket Sort Implementation ; Style: Romeo and Juliet
enum {
  ROMEO = 'R',
  JULIET = 'J',
  BUCKETS = 10
};

static void loveAtFirstSight(int *romeo, int *juliet) {
  int bucket[BUCKETS];

  *romeo %= BUCKETS;
  *juliet %= BUCKETS;

  bucket[*romeo] = *romeo;
  bucket[*juliet] = *juliet;
}

static void wooing(int *romeo, int *juliet) {
  int bucket[BUCKETS];

  memset(bucket, -1, sizeof(int) * BUCKETS);

  for (int i = 0; i < BUCKETS; i++) {
    if (bucket[i] == *romeo) {
      bucket[i] = *juliet;
    } else if (bucket[i] == *juliet) {
      bucket[i] = *romeo;
    } else if (bucket[i] == -1) {
      bucket[i] = *romeo;
    }
  }

  *romeo = bucket[*romeo];
  *juliet = bucket[*juliet];
}

static void consummation(int *romeo, int *juliet) {
  if (*romeo == *juliet) {
    printf("Romeo and Juliet are now one.\n");
  } else {
    printf("Romeo and Juliet are still apart.\n");
  }
}

int main(void) {
  int romeo = ROMEO;
  int juliet = JULIET;

  loveAtFirstSight(&romeo, &juliet);
  wooing(&romeo, &juliet);
  consummation(&romeo, &juliet);

  return 0;
}