#pragma once
#include <errno.h>
#include <limits.h>
#include <stdbool.h>
#include <stdlib.h>

static bool number(const char *arg, int *value, int minimum) {
    char *end;
    errno = 0;
    const long n = strtol(arg, &end, 10);
    if (errno || end == arg || *end || n < minimum || n > INT_MAX) return false;
    *value = (int)n;
    return true;
}
