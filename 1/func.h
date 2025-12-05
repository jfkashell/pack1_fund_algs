#ifndef FUNC_H
#define FUNC_H

#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <limits.h>
#include <ctype.h>
#include <string.h>

typedef enum {
    STATUS_OK,
    STATUS_ERROR_INVALID_INPUT,
    STATUS_ERROR_OVERFLOW,
    STATUS_ERROR_NO_RESULT,
    STATUS_ERROR_MEMORY,
    STATUS_ERROR_EMPTY_INPUT
} status_code_t;

status_code_t string_to_long(const char *str, long long *result);

status_code_t task_h(long long x, int *buffer, size_t *count);

status_code_t task_p(long long x, bool *is_prime);

status_code_t task_s(long long x, char *buffer, size_t size);

status_code_t task_e(long long x, long long result_table[10][10]);

status_code_t task_a(long long x, long long *sum);

status_code_t task_f(long long x, unsigned long long *fact);

#endif