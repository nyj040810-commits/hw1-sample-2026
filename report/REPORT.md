# 정렬 알고리즘 비교 보고서

## 복원 안내

2026년 9월 30일 과제 수행 당시 작성한 코드가
GitHub에 정상적으로 반영되지 않았다.
기존 Codespaces가 삭제되어 당시 작업 기록을 바탕으로
코드를 복원하고 다시 검증하였다.

## 1. 비교 알고리즘

| 알고리즘 | 평균 시간복잡도 | 추가 공간 | 안정성 |
|---|---|---|---|
| Insertion Sort | O(n²) | O(1) | Stable |
| Merge Sort | O(n log n) | O(n) | Stable |
| Heap Sort | O(n log n) | O(1) | Unstable |

## 2. 구현 및 AI 학습

Insertion Sort는 정렬된 구간에 원소를 삽입한다.
Merge Sort는 배열을 분할한 후 병합한다.
Heap Sort는 최대 힙을 구성하고 최댓값을
배열 뒤쪽으로 이동시키는 과정을 반복한다.

수업에서 다루지 않은 Heap Sort는 AI의 도움을 받아
이진 힙의 배열 표현, siftDown 연산,
시간복잡도와 안정성을 학습하고 구현하였다.

## 3. 검증

make test 실행 결과:
42 checks, 0 failures

복원 후 비교 횟수, 이동 횟수, 추가 메모리 사용량을
기존 실험 기록과 대조하여 일치함을 확인하였다.
실행 시간은 재측정 환경에 따라 달라질 수 있다.

## 4. 복원 후 실험 결과

입력 형태별 실험은 n=4000에서 3회 실행하였으며,
입력 크기별 실험은 무작위 입력에서 1회 실행하였다.

| 입력 | n | 알고리즘 | 시간(ms) | 비교 | 이동 | 메모리(B) |
|---|---:|---|---:|---:|---:|---:|
| random | 4000 | insertionSort | 44.342 | 3950647 | 3950655 | 8 |
| random | 4000 | mergeSort | 0.878 | 45482 | 90346 | 32008 |
| random | 4000 | heapSort | 0.981 | 83455 | 133131 | 8 |
| sorted | 4000 | insertionSort | 0.011 | 3999 | 0 | 8 |
| sorted | 4000 | mergeSort | 0.029 | 3999 | 0 | 32008 |
| sorted | 4000 | heapSort | 0.949 | 86576 | 141426 | 8 |
| reversed | 4000 | insertionSort | 77.907 | 8001999 | 8005998 | 8 |
| reversed | 4000 | mergeSort | 0.837 | 28175 | 95808 | 32008 |
| reversed | 4000 | heapSort | 1.35 | 80151 | 124308 | 8 |
| few-unique | 4000 | insertionSort | 38.59 | 3575497 | 3575032 | 8 |
| few-unique | 4000 | mergeSort | 0.747 | 43767 | 89342 | 32008 |
| few-unique | 4000 | heapSort | 0.843 | 75542 | 116982 | 8 |
| random | 1000 | insertionSort | 2.31 | 255273 | 255280 | 8 |
| random | 1000 | mergeSort | 0.181 | 9350 | 18490 | 8008 |
| random | 1000 | heapSort | 0.211 | 16808 | 27156 | 8 |
| random | 2000 | insertionSort | 9.776 | 998714 | 998721 | 8 |
| random | 2000 | mergeSort | 0.397 | 20730 | 41128 | 16008 |
| random | 2000 | heapSort | 0.456 | 37684 | 60447 | 8 |
| random | 4000 | insertionSort | 43.622 | 3950647 | 3950655 | 8 |
| random | 4000 | mergeSort | 1.23 | 45482 | 90346 | 32008 |
| random | 4000 | heapSort | 1.492 | 83455 | 133131 | 8 |
| random | 8000 | insertionSort | 147.396 | 15966683 | 15966691 | 8 |
| random | 8000 | mergeSort | 2.184 | 99012 | 196814 | 64008 |
| random | 8000 | heapSort | 2.208 | 182934 | 290199 | 8 |


## 5. 그래프

![입력 크기별 비교 횟수](growth-compares-log.svg)

![입력 크기별 실행 시간](growth-time-log.svg)

![입력 형태별 실행 시간](input-shapes-time-log.svg)

![추가 메모리](input-shapes-memory.svg)

## 6. 결론

Insertion Sort는 이미 정렬된 입력에서 효율적이지만
무작위 및 역순 입력에서는 비교 횟수가 크게 증가한다.

Merge Sort와 Heap Sort는 입력 크기가 증가할 때
O(n log n)에 가까운 증가 추세를 보인다.

Merge Sort는 안정 정렬이지만 추가 배열이 필요하며,
Heap Sort는 추가 공간이 적지만 안정성을 보장하지 않는다.

## 참고 자료

- https://en.wikipedia.org/wiki/Heapsort
- https://en.wikipedia.org/wiki/Sorting_algorithm
- ChatGPT (Heap Sort 학습 및 코드 복원 지원)

## GitHub

https://github.com/nyj040810-commits/hw1-sample-2026
