#include <stdio.h>
#include <stdlib.h>

int power(int m, int n)
{
    int p = 1;
    for (int i = 0; i < n; ++i)
        p *= m;
    return p;
}

int pow_sum(int m, int n)
{
    if (n < 0)
        return 0;
    int sum = 0;
    for (int i = 0; i <= n; ++i)
        sum += power(m, i);
    return sum;
}

int cmp(const void *a, const void *b)
{
    int x = *(const int *)a;
    int y = *(const int *)b;
    return (x > y) - (x < y);
}

int main (int argc, char *argv[])
{
  if (argc != 2) {
    fprintf(stderr, "USAGE: ./day5 foo.txt\n");
    return -1;
  }

  FILE *f = fopen(argv[1], "r");
  char c;
  int n_buttons = 0;

  while ((c = fgetc(f)) != EOF)
      if (c == '[')
          ++n_buttons;

  int *nums = malloc(pow_sum(n_buttons, 3) * sizeof(int));

  for (int i = 0; i < 3; ++i) {
      // j represents previous memoized window
      for (int j = pow_sum(n_buttons, i-1); j < pow_sum(n_buttons, i); ++j) {
          int prev = nums[j];
          int curr;

          rewind(f);
          // apply each button k to each memo j in window
          for (int k = 0; k < n_buttons; ++k) {
              int index = j * n_buttons + k + 1;
              while ((c = fgetc(f)) != '['); // get to next button
              switch (c = fgetc(f)) {
                  case '*':
                      fscanf(f, "%d", &curr);
                      nums[index] = prev * curr;
                      break;
                  case '/':
                      fscanf(f, "%d", &curr);
                      nums[index] = prev / curr;
                      break;
                  case 'o':;
                      char buffer[8];
                      snprintf(buffer, sizeof(buffer), "%o", prev);
                      nums[index] = atoi(buffer);
                      break;
                  case 'b':
                      nums[index] = prev / 10;
                      break;
                  default:
                      ungetc(c, f);
                      fscanf(f, "%d", &curr);
                      if ((c = fgetc(f)) == ']')
                          nums[index] = prev * 10 + curr;
                      else {
                          int swap, result = 0, multiplier = 1, prev_copy = prev;
                          fscanf(f, ">%d", &swap);
                          if (prev_copy == 0 && curr == 0) {
                              nums[index] = swap;
                              break;
                          }
                          while (prev_copy > 0) {
                              int digit = prev_copy % 10;
                              if (digit == curr)
                                  digit = swap;
                              result += multiplier * digit;
                              prev_copy /= 10;
                              multiplier *= 10;
                          }
                          nums[index] = result;
                      }
              }
          }
      }
  }

  qsort(nums, pow_sum(n_buttons, 3), sizeof(nums[0]), cmp);
  int prev = 0;
  unsigned long sum = 0;
  for (int i = 0; i < pow_sum(n_buttons, 3); ++i) {
      if (nums[i] != prev) {
          prev = nums[i];
          sum += prev;
      }
  }

  printf("%lu\n", sum);
}
