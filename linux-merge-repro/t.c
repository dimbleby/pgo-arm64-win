#include <stdio.h>
static int add(int a, int b) { return a + b; }
static int sub(int a, int b) { return a - b; }
int (*volatile fp)(int, int);
int decide(int a, int b) { return (a && b) ? 1 : 0; }  /* MC/DC: tiny bitmap */
int main(int argc, char **argv) {
  fp = argc > 1 ? sub : add;           /* indirect call -> value profiling */
  int s = 0;
  for (int i = 0; i < 100; i++) s += fp(i, decide(i & 1, i & 2));
  printf("%d\n", s);
  return 0;
}
