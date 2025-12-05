#include "func.h"

status_code_t parse_uint(const char *str, unsigned int *result) {
    if (str == NULL || result == NULL) return STATUS_ERROR_INVALID_INPUT;
    
    const char *p = str;

    while (isspace((unsigned char)*p)) {
        p++;
    }

    if (*p == '-') return STATUS_ERROR_INVALID_INPUT;
    if (*p == '+') p++;

    if (!isdigit((unsigned char)*p)) {
        return STATUS_ERROR_INVALID_INPUT;
    }

    unsigned int acc = 0;
    
    while (isdigit((unsigned char)*p)) {
        int digit = *p - '0';

        if (acc > (UINT_MAX - digit) / 10) {
            return STATUS_ERROR_INVALID_INPUT;
        }

        acc = acc * 10 + digit;
        p++;
    }

    while (*p != '\0') {
        if (!isspace((unsigned char)*p)) {
            return STATUS_ERROR_INVALID_INPUT;
        }
        p++;
    }

    *result = acc;
    return STATUS_OK;
}

bool is_prime(unsigned int num) {
    if (num <= 1) return false;
    if (num <= 3) return true;
    if (num % 2 == 0 || num % 3 == 0) return false;

    for (unsigned int i = 5; i * i <= num; i += 6) {
        if (num % i == 0 || num % (i + 2) == 0) return false;
    }
    return true;
}

status_code_t get_nth_prime(unsigned int n, unsigned int *result) {
    if (n == 0) return STATUS_ERROR_INVALID_INPUT;
    
    unsigned int count = 0;
    unsigned int candidate = 2;

    while (count < n) {
        if (is_prime(candidate)) {
            count++;
            if (count == n) {
                *result = candidate;
                return STATUS_OK;
            }
        }
        candidate++;
    }
    return STATUS_OK;
}