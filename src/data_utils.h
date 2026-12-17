#ifndef DATA_UTILS_H
#define DATA_UTILS_H

#include <stdbool.h>
#include <inttypes.h>

#define ARRAY_LEN(arr) (sizeof(arr) / sizeof(arr[0]))

bool arr_contains(const char *const *arr, const char *action, size_t len);

int64_t current_time();

#endif