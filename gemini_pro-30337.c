//GEMINI-pro DATASET v1.0 Category: Alien Invasion Probability Calculator ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
//based on: drake equation https://en.wikipedia.org/wiki/Drake_equation
const double R_star = 7.33;  //stars per cubic kpc
const double f_p = 0.12;   //fraction of stars with planets
const double n_e = 2;     //mean number of planets per star with an environment suitable for life
const double f_l = 0.01;  //fraction of suitable planets with life
const double f_i = 0.001; //fraction of planets with life that develop intelligent life
const double f_c = 0.0001; //fraction of planets with intelligent life that develop civilizations
const double L = 10000;    //yrs a civilization is detectable
const double years_per_kpc = 3.086e13;  //yrs per kpc
const double d_max = 30;   //kpc
const double v = 100;     //m/s, speed of alien civilization
const double t_round_trip = 2;  //yrs it takes for a signal to reach us and be responded to

typedef struct {
  int stars;
  double planets;
  double habitable;
  double life;
  double intell;
  double civi;
} planet_t;

typedef struct {
  planet_t with_civs;
  planet_t reachable;
  planet_t reachable_with_civs;
} result_t;

void init_result(result_t *r) {
  r->with_civs.stars = 0;
  r->with_civs.planets = 0;
  r->with_civs.habitable = 0;
  r->with_civs.life = 0;
  r->with_civs.intell = 0;
  r->with_civs.civi = 0;

  r->reachable.stars = 0;
  r->reachable.planets = 0;
  r->reachable.habitable = 0;
  r->reachable.life = 0;
  r->reachable.intell = 0;
  r->reachable.civi = 0;

  r->reachable_with_civs.stars = 0;
  r->reachable_with_civs.planets = 0;
  r->reachable_with_civs.habitable = 0;
  r->reachable_with_civs.life = 0;
  r->reachable_with_civs.intell = 0;
  r->reachable_with_civs.civi = 0;
}

result_t calc_results(double volume) {
  double habitable = L * R_star * f_p * n_e * f_l * f_i * f_c;
  double reachable = M_PI * 4 / 3 * pow(d_max, 3) * R_star * f_p * n_e * f_l * f_i * f_c;
  double reachable_with_civs = reachable * habitable;
  result_t r;
  init_result(&r);

  r.with_civs.stars = round(R_star * f_p * n_e * f_l * f_i * f_c * volume);
  r.with_civs.planets = round(f_p * n_e * f_l * f_i * f_c * volume);
  r.with_civs.habitable = round(n_e * f_l * f_i * f_c * volume);
  r.with_civs.life = round(f_l * f_i * f_c * volume);
  r.with_civs.intell = round(f_i * f_c * volume);
  r.with_civs.civi = round(f_c * volume);

  r.reachable.stars = round(M_PI * 4 / 3 * pow(d_max, 3) * R_star * f_p * n_e * f_l * f_i * f_c);
  r.reachable.planets = round(M_PI * 4 / 3 * pow(d_max, 3) * R_star * f_p * n_e * f_l * f_i * f_c);
  r.reachable.habitable = round(M_PI * 4 / 3 * pow(d_max, 3) * R_star * f_p * n_e * f_l * f_i * f_c);
  r.reachable.life = round(M_PI * 4 / 3 * pow(d_max, 3) * R_star * f_p * n_e * f_l * f_i * f_c);
  r.reachable.intell = round(M_PI * 4 / 3 * pow(d_max, 3) * R_star * f_p * n_e * f_l * f_i * f_c);
  r.reachable.civi = round(M_PI * 4 / 3 * pow(d_max, 3) * R_star * f_p * n_e * f_l * f_i * f_c);

  r.reachable_with_civs.stars = round(reachable_with_civs);
  r.reachable_with_civs.planets = round(reachable_with_civs);
  r.reachable_with_civs.habitable = round(reachable_with_civs);
  r.reachable_with_civs.life = round(reachable_with_civs);
  r.reachable_with_civs.intell = round(reachable_with_civs);
  r.reachable_with_civs.civi = round(reachable_with_civs);

  return r;
}

void print_results(result_t r) {
  printf("Stars with civilizations: %d\n", r.with_civs.stars);
  printf("Planets with civilizations: %lf\n", r.with_civs.planets);
  printf("Habitable planets with civilizations: %lf\n", r.with_civs.habitable);
  printf("Planets with life and civilizations: %lf\n", r.with_civs.life);
  printf("Planets with intelligent life and civilizations: %lf\n", r.with_civs.intell);
  printf("Planets with civilizations within our reach: %lf\n", r.reachable_with_civs.civi);
  printf("Probability of invasion: %lf\n", r.reachable_with_civs.civi / (r.reachable_with_civs.civi + v * t_round_trip));
}

int main() {
  double volume = 4 / 3 * M_PI * pow(d_max * years_per_kpc * v * L, 3);
  result_t r = calc_results(volume);
  print_results(r);
  return 0;
}