#include "utils.h"
#include <string.h>

void remove_spaces (char *str)
{
    unsigned idx;

    for (idx = 0; idx < strlen(str);) {
        if (str[idx] == ' ' || str[idx] == '\t') {
            str[idx] = str[idx+1];
            continue;
        }
        idx++;
    }
}
