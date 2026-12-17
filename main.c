#include "dict.h"

#include <stdio.h>

int main() {
    dict *d = newDict();

    if (d == NULL) {
        printf("Failed to load dictionary\n");
        return 1;
    }

    for (size_t i = 0; i < d->words[2].englishCount; i++) {
        printf("%s\n", d->words[2].english[i]);
    }

    freeDict(d);
    return 0;
}