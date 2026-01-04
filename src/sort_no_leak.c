#include <stdio.h>
#include <stdlib.h>

int input(int *a, int n);
void output(int *a, int n);
void sort(int *a, int n);

int main() {
    int n;
    if (scanf("%d", &n) != 1) {
        printf("n/a");
        return 1;
    }
    int *data = (int *)calloc(n, sizeof(int));
    if (input(data, n)) {
        printf("n/a");
        return 1;
    };
    sort(data, n);
    output(data, n);
    free(data);
    return 0;
}

int input(int *a, int n) {
    float c = 0;
    for (int *p = a; p - a < n; p++) {
        if (scanf("%f", &c) == 1 && (int)c == c) {
            *p = (int)c;
        } else
            return 1;
    }
    return 0;
}

void output(int *a, int n) {
    for (int *p = a; p - a < n; p++) {
        if (p - a != n - 1)
            printf("%d ", *p);
        else
            printf("%d", *p);
    }
}

void sort(int *a, int n) {
    for (int *p = a; p - a < n - 1; p++) {
        for (int *j = a; j - a < n - 1 - (p - a); j++) {
            if (*j > *(j + 1)) {
                int temp = *j;
                *j = *(j + 1);
                *(j + 1) = temp;
            }
        }
    }
}