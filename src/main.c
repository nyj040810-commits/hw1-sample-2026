#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "bench.h"
#include "sort.h"

typedef struct Spec {
    const char *scope;
    InputKind kind;
    size_t n;
    int reps;
} Spec;

static const Spec SPECS[] = {
    {"kinds", INPUT_RANDOM, 4000, 3},
    {"kinds", INPUT_SORTED, 4000, 3},
    {"kinds", INPUT_REVERSED, 4000, 3},
    {"kinds", INPUT_FEW_UNIQUE, 4000, 3},
    {"growth", INPUT_RANDOM, 1000, 1},
    {"growth", INPUT_RANDOM, 2000, 1},
    {"growth", INPUT_RANDOM, 4000, 1},
    {"growth", INPUT_RANDOM, 8000, 1},
};

static const size_t SPEC_COUNT =
    sizeof(SPECS) / sizeof(SPECS[0]);

static const char *inputKindKey(InputKind kind) {
    switch (kind) {
        case INPUT_RANDOM: return "random";
        case INPUT_SORTED: return "sorted";
        case INPUT_REVERSED: return "reversed";
        case INPUT_FEW_UNIQUE: return "few-unique";
        default: return "unknown";
    }
}

int main(int argc, char **argv) {
    int csv = argc > 1 && strcmp(argv[1], "--csv") == 0;

    if (csv) {
        printf("scope,input,n,algo,millis,compares,moves,extraBytes,maxDepth,sorted,stable\n");
    } else {
        printf("=== 정렬 비교: 삽입 · 병합 · 힙 ===\n");
        printf("원소 크기: %zu B\n", sizeof(Record));

        for (size_t k = 0; k < SORT_ALGORITHM_COUNT; k++) {
            const SortAlgorithm *a = &SORT_ALGORITHMS[k];

            printf("%-14s %-14s %-10s %s\n",
                   a->name,
                   a->timeComplexity,
                   a->spaceComplexity,
                   a->stable ? "stable" : "unstable");
        }
    }

    for (size_t s = 0; s < SPEC_COUNT; s++) {
        const Spec *spec = &SPECS[s];

        Record *input = malloc(spec->n * sizeof(Record));
        if (input == NULL) return 1;

        makeInput(input, spec->n, spec->kind, 20260901u);

        if (!csv) {
            printf("\n[%s / %s / n = %zu / reps = %d]\n",
                   spec->scope,
                   inputKindKey(spec->kind),
                   spec->n,
                   spec->reps);

            printf("%-14s %10s %12s %12s %10s %6s %6s %6s\n",
                   "Algorithm", "Time(ms)", "Compares",
                   "Moves", "Memory(B)", "Depth",
                   "Sorted", "Stable");
        }

        for (size_t k = 0; k < SORT_ALGORITHM_COUNT; k++) {
            BenchResult r = benchRun(
                &SORT_ALGORITHMS[k],
                input,
                spec->n,
                spec->reps
            );

            if (csv) {
                printf("%s,%s,%zu,%s,%.3f,%zu,%zu,%zu,%zu,%d,%d\n",
                       spec->scope,
                       inputKindKey(spec->kind),
                       spec->n,
                       r.algo->name,
                       r.millis,
                       r.stats.compares,
                       r.stats.moves,
                       r.stats.extraBytes,
                       r.stats.maxDepth,
                       r.sorted,
                       r.stable);
            } else {
                printf("%-14s %10.3f %12zu %12zu %10zu %6zu %6s %6s\n",
                       r.algo->name,
                       r.millis,
                       r.stats.compares,
                       r.stats.moves,
                       r.stats.extraBytes,
                       r.stats.maxDepth,
                       r.sorted ? "yes" : "no",
                       r.stable ? "yes" : "no");
            }
        }

        free(input);
    }

    return 0;
}
