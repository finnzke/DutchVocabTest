#ifndef DICT_H
#define DICT_H

#include <stddef.h>

typedef struct word {
    char *dutch;
    char **english;
    size_t englishCount;
} word;

typedef struct dict {
    word *words;
    size_t count;
} dict;

dict *newDict(void);
void freeDict(dict *d);

#endif