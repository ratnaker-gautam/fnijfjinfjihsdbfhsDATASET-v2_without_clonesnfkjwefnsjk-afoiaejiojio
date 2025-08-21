//GEMINI-pro DATASET v1.0 Category: Mortgage Calculator ; Style: irregular
#define FOR(i, a, b) for (register int i = a; i < b; i++)
#define LO(HI) FOR(i, 0, HI)
#define SIZEOF(arr) ((sizeof(arr) / sizeof(0[arr])) / sizeof(0))

typedef unsigned char byte;
typedef unsigned long long ull;
typedef struct {
  char *name;
  ull value;
  byte flags;
} var;

ull sum(var *va, int s) {
  ull v = 0;
  LO(s) v += va[i].value;
  return v;
}

ull read_int(char *str, int *end) {
  ull v = 0;
  byte flg = 1;
  while (*str != '\0') {
    char ch = *str;
    if (ch == '-')
      flg = -1;
    else if (ch >= '0' && ch <= '9')
      v = v * 10 + ch - '0';
    if (*str != '\0') str++;
    if (*str == '\0' && *end == 1) break;
    if (flg == -1) v = -v;
  }
  if (end) *end = flg;
  return v;
}

ull interest(ull p, double r, int n) { return p * (1 + r / n) / (1 - pow(1 + r / n, -n)) / n; }

int main() {
  var va[] = {
      {"principal", 0, 0},
      {"rate", 0, 0},
      {"term", 0, 0}};
  char str[7];
  puts("Enter 'principal': ");
  gets(str);
  va[0].value = read_int(str, &va[0].flags);
  puts("Enter 'rate': ");
  gets(str);
  va[1].value = read_int(str, &va[1].flags) * 0.01;
  puts("Enter 'term': ");
  gets(str);
  va[2].value = read_int(str, &va[2].flags);
  if (va[0].value == 0 || va[1].value == 0 || va[2].value == 0) {
    puts("Invalid input detected. Exiting");
    return 1;
  }
  ull mnthly_pay = sum(va, SIZEOF(va)) * interest(va[0].value, va[1].value, 12);
  printf("Monthly Payment: %llu", mnthly_pay);
  return 0;
}