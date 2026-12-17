#include <stdbool.h>
#include <stdlib.h>
#include <string.h>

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