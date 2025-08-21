//GEMINI-pro DATASET v1.0 Category: Scientific Calculator Implementation ; Style: puzzling
#include <stdio.h>
#include <math.h>

int main() {
  int a, b, c, d, e, f, g, h, i, j, k, l, m, n, o, p, q, r, s, t, u, v, w, x, y, z;
  char op;

  printf("Enter two numbers: ");
  scanf("%d %d", &a, &b);

  printf("Enter an operator (+, -, *, /): ");
  scanf(" %c ", &op);

  switch (op) {
    case '+':
      c = a + b;
      printf("Sum: %d", c);
      break;
    case '-':
      d = a - b;
      printf("Difference: %d", d);
      break;
    case '*':
      e = a * b;
      printf("Product: %d", e);
      break;
    case '/':
      if (b == 0) {
        printf("Error: Division by zero");
      } else {
        f = a / b;
        printf("Quotient: %d", f);
      }
      break;
    case '^':
      g = pow(a, b);
      printf("Power: %d", g);
      break;
    case '%':
      h = a % b;
      printf("Remainder: %d", h);
      break;
    case 's':
      i = sin(a);
      printf("Sine: %d", i);
      break;
    case 'c':
      j = cos(a);
      printf("Cosine: %d", j);
      break;
    case 't':
      k = tan(a);
      printf("Tangent: %d", k);
      break;
    case 'l':
      l = log(a);
      printf("Logarithm: %d", l);
      break;
    case 'e':
      m = exp(a);
      printf("Exponential: %d", m);
      break;
    case 'a':
      n = fabs(a);
      printf("Absolute Value: %d", n);
      break;
    case 'r':
      o = sqrt(a);
      printf("Square Root: %d", o);
      break;
    case 'f':
      p = floor(a);
      printf("Floor: %d", p);
      break;
    case 'C':
      q = ceil(a);
      printf("Ceiling: %d", q);
      break;
    case 'R':
      r = round(a);
      printf("Round: %d", r);
      break;
    case 'T':
      s = trunc(a);
      printf("Truncate: %d", s);
      break;
    case 'F':
      t = fmod(a, b);
      printf("Remainder: %d", t);
      break;
    case 'M':
      u = fmax(a, b);
      printf("Maximum: %d", u);
      break;
    case 'N':
      v = fmin(a, b);
      printf("Minimum: %d", v);
      break;
    case 'P':
      w = pow(a, b);
      printf("Power: %d", w);
      break;
    case 'S':
      x = sin(a);
      printf("Sine: %d", x);
      break;
    case 'O':
      y = cos(a);
      printf("Cosine: %d", y);
      break;
    case 'H':
      z = tan(a);
      printf("Tangent: %d", z);
      break;
    default:
      printf("Invalid operator");
  }

  return 0;
}