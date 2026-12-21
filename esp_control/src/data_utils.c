#include <stdbool.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <inttypes.h>

#include "data_utils.h"

bool arr_contains(const char *const *arr, const char *action, size_t len){
    if (!action || !arr){
        return false;
    }

    for (size_t i = 0; i < len; i++){
        if (strcmp(arr[i], action) == 0){
            return true;
        }
    }

    return false;
}

int64_t current_time(){
    struct timespec ts;

    if (clock_gettime(CLOCK_MONOTONIC, &ts) != 0){
        return -1;
    }

    return (uint64_t)ts.tv_sec * 1000 + ts.tv_nsec / 1000000;
}