#include <stdio.h>
#include <stdlib.h>

void parse_args(int argc, char *argv[argc + 1], double *out) {
  for (int i = 1; i < argc; ++i) {
    double a = strtod(argv[i], nullptr);
    out[i - 1] = a;
  }
}

void mysort(double *A, double *B, size_t len) {
  if (len < 2) {
    return;
  } else if (len == 2) {
    if (A[0] > A[1]) {
      double tmp = A[0];
      A[0] = A[1];
      A[1] = tmp;
    }
  } else {
    size_t head_len = len / 2;
    size_t tail_len = len - head_len;
    mysort(A, B, head_len);
    mysort(&A[head_len], &B[head_len], tail_len);
    // merge
    size_t head_i = 0;
    size_t tail_i = 0;
    for (size_t i = 0; i < len; ++i) {
      if (head_i == head_len) {
        B[i] = A[head_len + tail_i];
        ++tail_i;
        continue;
      }
      if (tail_i == tail_len) {
        B[i] = A[head_i];
        ++head_i;
        continue;
      }
      if (A[head_i] <= A[head_len + tail_i]) {
        B[i] = A[head_i];
        ++head_i;
      } else {
        B[i] = A[head_len + tail_i];
        ++tail_i;
      }
    }
    for (size_t i = 0; i < len; ++i) {
      A[i] = B[i];
    }
  }
}

bool sorted(double *A, size_t len) {
  for (size_t i = 0; i < len - 1; ++i) {
    if (A[i] > A[i + 1]) {
      return false;
    }
  }
  return true;
}

int main(int argc, char *argv[argc + 1]) {
  size_t len = argc - 1;
  int a;
  double *A = malloc(len * sizeof(double));
  double *B = malloc(len * sizeof(double));
  parse_args(argc, argv, A);
  mysort(A, B, len);
  free(B);
  bool success = sorted(A, len);
  if (success) {
    puts("Success\n");
  } else {
    puts("Failed\n");
  }
  for (size_t i = 0; i < argc - 1; ++i) {
    printf("%f, ", A[i]);
  }
  free(A);

  return EXIT_SUCCESS;
}
