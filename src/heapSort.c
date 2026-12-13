/*
 * 힙 정렬(Heap Sort)
 * 최대 힙을 구성한 뒤 최댓값을 배열 뒤쪽으로 이동한다.
 *
 * 시간복잡도: O(n log n)
 * 추가 공간복잡도: O(1)
 * 불안정 정렬
 */

#include "sort.h"
#include "sortctx.h"

static void siftDown(SortCtx *c, size_t root, size_t n) {
    while (1) {
        size_t largest = root;
        size_t left = 2 * root + 1;
        size_t right = left + 1;

        if (left < n &&
            sortCompareAt(c, left, largest) > 0) {
            largest = left;
        }

        if (right < n &&
            sortCompareAt(c, right, largest) > 0) {
            largest = right;
        }

        if (largest == root) {
            break;
        }

        sortSwap(c, root, largest);
        root = largest;
    }
}

void heapSort(void *base, size_t n, size_t size,
              SortCompare cmp, SortStats *stats) {
    SortCtx c;

    if (!sortBegin(&c, base, n, size, cmp, stats)) {
        return;
    }

    for (size_t i = n / 2; i > 0; i--) {
        siftDown(&c, i - 1, n);
    }

    for (size_t end = n; end > 1; end--) {
        sortSwap(&c, 0, end - 1);
        siftDown(&c, 0, end - 1);
    }

    sortEnd(&c);
}
