#include <assert.h>
#include <string.h>
#include <stdio.h>
#include "func.h"

void run_tests() {
    long long val;
    bool is_prime;
    unsigned long long fact;
    status_code_t st;
    int buffer[100];
    size_t count;
    char hex_buf[128];
    long long table[10][10];

    st = string_to_long("123", &val);
    assert(st == STATUS_OK && val == 123);
    st = string_to_long("-123", &val);
    assert(st == STATUS_OK && val == -123);
    st = string_to_long("12a", &val);
    assert(st == STATUS_ERROR_INVALID_INPUT);
    st = string_to_long("99999999999999999999999", &val);
    assert(st == STATUS_ERROR_OVERFLOW);
    st = string_to_long("", &val);
    assert(st == STATUS_ERROR_EMPTY_INPUT);

    st = task_h(20, buffer, &count);
    assert(st == STATUS_OK);
    assert(count == 5);
    assert(buffer[0] == 20);
    assert(buffer[4] == 100);
    
    st = task_h(105, buffer, &count);
    assert(st == STATUS_ERROR_NO_RESULT);
    
    st = task_h(0, buffer, &count);
    assert(st == STATUS_ERROR_INVALID_INPUT);

    st = task_p(7, &is_prime);
    assert(st == STATUS_OK && is_prime == true);
    st = task_p(10, &is_prime);
    assert(st == STATUS_OK && is_prime == false);
    st = task_p(1, &is_prime);
    assert(st == STATUS_ERROR_INVALID_INPUT);
    st = task_p(-5, &is_prime);
    assert(st == STATUS_ERROR_INVALID_INPUT);

    st = task_s(10, hex_buf, sizeof(hex_buf));
    assert(st == STATUS_OK && strcmp(hex_buf, "A") == 0);
    st = task_s(255, hex_buf, sizeof(hex_buf));
    assert(st == STATUS_OK && strcmp(hex_buf, "F F") == 0);
    st = task_s(0, hex_buf, sizeof(hex_buf));
    assert(st == STATUS_OK && strcmp(hex_buf, "0") == 0);
    st = task_s(16, hex_buf, 2);
    assert(st == STATUS_ERROR_MEMORY);

    st = task_e(5, table);
    assert(st == STATUS_OK);
    assert(table[0][0] == 1);
    assert(table[1][2] == 8);
    assert(table[9][0] == 10);
    st = task_e(11, table);
    assert(st == STATUS_ERROR_INVALID_INPUT);
    st = task_e(0, table);
    assert(st == STATUS_ERROR_INVALID_INPUT);

    st = task_a(5, &val); 
    assert(st == STATUS_OK && val == 15);
    st = task_a(1, &val);
    assert(st == STATUS_OK && val == 1);
    st = task_a(-5, &val);
    assert(st == STATUS_ERROR_INVALID_INPUT);
    st = task_a(3037000500LL, &val);
    assert(st == STATUS_ERROR_OVERFLOW);

    st = task_f(5, &fact);
    assert(st == STATUS_OK && fact == 120);
    st = task_f(0, &fact);
    assert(st == STATUS_OK && fact == 1);
    st = task_f(25, &fact);
    assert(st == STATUS_ERROR_OVERFLOW);
    st = task_f(-1, &fact);
    assert(st == STATUS_ERROR_INVALID_INPUT);

    printf("All manual assertions passed!\n");
}

int main() {
    run_tests();
    return 0;
}