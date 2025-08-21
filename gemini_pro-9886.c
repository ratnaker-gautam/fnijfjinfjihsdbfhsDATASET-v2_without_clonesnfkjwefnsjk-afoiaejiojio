//GEMINI-pro DATASET v1.0 Category: Math exercise ; Style: ultraprecise
typedef struct {
  double re;
  double im;
} complex;

complex cadd(complex a, complex b) {
  complex c;
  c.re = a.re + b.re;
  c.im = a.im + b.im;
  return c;
}

complex csub(complex a, complex b) {
  complex c;
  c.re = a.re - b.re;
  c.im = a.im - b.im;
  return c;
}

complex cmul(complex a, complex b) {
  complex c;
  c.re = a.re * b.re - a.im * b.im;
  c.im = a.re * b.im + a.im * b.re;
  return c;
}

complex cdiv(complex a, complex b) {
  complex c;
  double denom = b.re * b.re + b.im * b.im;
  c.re = (a.re * b.re + a.im * b.im) / denom;
  c.im = (a.im * b.re - a.re * b.im) / denom;
  return c;
}

complex cexp(complex z) {
  double exp_re = exp(z.re);
  double exp_im = cos(z.im) * sinh(z.im);
  return (complex){exp_re, exp_im};
}

complex clog(complex z) {
  double abs_z = sqrt(z.re * z.re + z.im * z.im);
  double arg_z = atan2(z.im, z.re);
  return (complex){log(abs_z), arg_z};
}

complex csqrt(complex z) {
  double abs_z = sqrt(z.re * z.re + z.im * z.im);
  double arg_z = atan2(z.im, z.re) / 2;
  return (complex){sqrt(abs_z) * cos(arg_z), sqrt(abs_z) * sin(arg_z)};
}

int main() {
  complex a = {1, 2};
  complex b = {3, 4};
  printf("a + b = (%f, %f)\n", cadd(a, b).re, cadd(a, b).im);
  printf("a - b = (%f, %f)\n", csub(a, b).re, csub(a, b).im);
  printf("a * b = (%f, %f)\n", cmul(a, b).re, cmul(a, b).im);
  printf("a / b = (%f, %f)\n", cdiv(a, b).re, cdiv(a, b).im);
  printf("exp(a) = (%f, %f)\n", cexp(a).re, cexp(a).im);
  printf("log(a) = (%f, %f)\n", clog(a).re, clog(a).im);
  printf("sqrt(a) = (%f, %f)\n", csqrt(a).re, csqrt(a).im);
  return 0;
}