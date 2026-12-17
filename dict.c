#include "dict.h"

#include <stdlib.h>
#include <stdio.h>
#include <string.h>

dict *newDict(void) {
    FILE *file = fopen("dict.txt", "r");
    if (file == NULL) {
        return NULL;
    }

    // count lines
    size_t count = 0;
    char buffer[256];

    while (fgets(buffer, sizeof(buffer), file) != NULL) {
        count++;
    }

    rewind(file);

    // create dictionary
    dict *d = malloc(sizeof(dict));
    if (d == NULL) {
        fclose(file);
        return NULL;
    }

    d->words = calloc(count, sizeof(word));
    if (d->words == NULL && count > 0) {
        free(d);
        fclose(file);
        return NULL;
    }

    d->count = 0;

    // read words
    while (d->count < count && fgets(buffer, sizeof(buffer), file) != NULL) {
        buffer[strcspn(buffer, "\r\n")] = '\0';

        char *separator = strchr(buffer, ':');
        if (separator == NULL) {
            continue;
        }

        *separator = '\0';

        word *w = &d->words[d->count];

        w->dutch = strdup(buffer);
        w->englishCount = 0;
        w->english = NULL;

        // split english translations
        char *token = strtok(separator + 1, ",");

        while (token != NULL) {
            char **temp = realloc(
                w->english,
                (w->englishCount + 1) * sizeof(char *)
            );

            if (temp == NULL) {
                freeDict(d);
                fclose(file);
                return NULL;
            }

            w->english = temp;
            w->english[w->englishCount] = strdup(token);

            if (w->english[w->englishCount] == NULL) {
                freeDict(d);
                fclose(file);
                return NULL;
            }

            w->englishCount++;
            token = strtok(NULL, ",");
        }

        if (w->dutch == NULL || w->englishCount == 0) {
            freeDict(d);
            fclose(file);
            return NULL;
        }

        d->count++;
    }

    fclose(file);
    return d;
}

void freeDict(dict *d) {
    if (d == NULL) {
        return;
    }

    for (size_t i = 0; i < d->count; i++) {
        free(d->words[i].dutch);

        for (size_t j = 0; j < d->words[i].englishCount; j++) {
            free(d->words[i].english[j]);
        }

        free(d->words[i].english);
    }

    free(d->words);
    free(d);
}