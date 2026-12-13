#include "sort.h"
#include "sortctx.h"
#include <stdlib.h>

static void updateDepth(SortCtx *c, size_t depth) {
    if (c->stats != NULL && depth > c->stats->maxDepth) {
        c->stats->maxDepth = depth;
    }
}

static void merge(SortCtx *c, char *aux,
                  size_t lo, size_t mid, size_t hi) {
    size_t i = lo, j = mid, k = lo;

    while (i < mid && j < hi) {
        if (sortCompareAt(c, i, j) <= 0) {
            sortMove(c, aux + k * c->size, sortElemAt(c, i));
            i++;
        } else {
            sortMove(c, aux + k * c->size, sortElemAt(c, j));
            j++;
        }
        k++;
    }

    while (i < mid) {
        sortMove(c, aux + k * c->size, sortElemAt(c, i));
        i++;
        k++;
    }

    while (j < hi) {
        sortMove(c, aux + k * c->size, sortElemAt(c, j));
        j++;
        k++;
    }

    for (k = lo; k < hi; k++) {
        sortMove(c, sortElemAt(c, k), aux + k * c->size);
    }
}

static void mergeSortRange(SortCtx *c, char *aux,
                           size_t lo, size_t hi,
                           size_t depth) {
    updateDepth(c, depth);

    if (hi - lo <= 1) return;

    size_t mid = lo + (hi - lo) / 2;

    mergeSortRange(c, aux, lo, mid, depth + 1);
    mergeSortRange(c, aux, mid, hi, depth + 1);

    if (sortCompareAt(c, mid - 1, mid) <= 0) return;

    merge(c, aux, lo, mid, hi);
}

void mergeSort(void *base, size_t n, size_t size,
               SortCompare cmp, SortStats *stats) {
    SortCtx c;

    if (!sortBegin(&c, base, n, size, cmp, stats)) return;

    char *aux = malloc(n * size);

    if (aux == NULL) {
        sortEnd(&c);
        return;
    }

    if (stats != NULL) {
        stats->extraBytes = size + n * size;
    }

    mergeSortRange(&c, aux, 0, n, 1);

    free(aux);
    sortEnd(&c);
}
