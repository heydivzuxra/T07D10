#include <stdio.h>
#include <stdlib.h>

int f1(int **a);
int f2(int **a);
int f3(int **a);
void sort(int **a, int m, int n);
int sum(int *a, int n);
void swap(int **a, int j);
int input(int **a, int m, int n);
void output(int **a, int m, int n);

int main() {
    int c, **a = NULL;
    char ch;
    if (scanf("%d%c", &c, &ch) != 2 || c > 3 || c < 1 || ch != '\n') {
        printf("n/a");
        return 1;
    }
    if (c == 1) {
        if (f1(a)) {
            printf("n/a");
            return 1;
        }
    } else if (c == 2) {
        if (f2(a)) {
            printf("n/a");
            return 1;
        }
    } else if (c == 3) {
        if (f3(a)) {
            printf("n/a");
            return 1;
        }
    }
    return 0;
}

int f1(int **a) {
    int m, n;
    if (scanf("%d %d", &m, &n) != 2) return 1;
    a = malloc(m * n * sizeof(int) + m * sizeof(int *));
    int *ptr = (int *)(a + m);
    for (int i = 0; i < m; i++) a[i] = ptr + i * n;
    if (input(a, m, n)) {
        free(a);
        return 1;
    }
    sort(a, m, n);
    output(a, m, n);
    free(a);
    return 0;
}

int f2(int **a) {
    int m, n;
    if (scanf("%d %d", &m, &n) != 2) return 1;
    a = malloc(m * sizeof(int *));
    for (int i = 0; i < m; i++) a[i] = malloc(n * sizeof(int));
    if (input(a, m, n)) {
        for (int i = 0; i < m; i++) free(a[i]);
        free(a);
        return 1;
    }
    sort(a, m, n);
    output(a, m, n);
    for (int i = 0; i < m; i++) free(a[i]);
    free(a);
    return 0;
}

int f3(int **a) {
    int m, n;
    if (scanf("%d %d", &m, &n) != 2) return 1;
    a = malloc(m * sizeof(int *));
    int *ptr = malloc(m * n * sizeof(int));
    for (int i = 0; i < m; i++) a[i] = ptr + i * n;
    if (input(a, m, n)) {
        free(ptr);
        free(a);
        return 1;
    }
    sort(a, m, n);
    output(a, m, n);
    free(ptr);
    free(a);
    return 0;
}

void sort(int **a, int m, int n) {
    for (int i = 0; i < m - 1; i++)
        for (int j = 0; j < m - 1 - i; j++) {
            if (sum(a[j], n) > sum(a[j + 1], n)) swap(a, j);
        }
}

int sum(int *a, int n) {
    int sum = 0;
    for (int i = 0; i < n; i++) sum += a[i];
    return sum;
}

void swap(int **a, int j) {
    int *temp = a[j];
    a[j] = a[j + 1];
    a[j + 1] = temp;
}

int input(int **a, int m, int n) {
    float c = 0;
    for (int i = 0; i < m; i++)
        for (int j = 0; j < n; j++) {
            if (scanf("%f", &c) == 1 && (int)c == c)
                a[i][j] = (int)c;

            else
                return 1;
        }
    return 0;
}

void output(int **a, int m, int n) {
    for (int i = 0; i < m; i++) {
        for (int j = 0; j < n; j++) {
            if (j != n - 1)
                printf("%d ", a[i][j]);
            else
                printf("%d", a[i][j]);
        }
        if (i != m - 1) printf("\n");
    }
}