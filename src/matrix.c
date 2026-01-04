#include <stdio.h>
#include <stdlib.h>
#define MAX 100

int input(int **a, int m, int n);
int f2(int **a);
int f3(int **a);
int f4(int **a);
void output(int **a, int m, int n);

int main() {
    int n, m, c;
    if (scanf("%d", &c) != 1) {
        printf("n/a");
        return 1;
    }
    if (c == 1) {
        if (scanf("%d %d", &m, &n) != 2) {
            printf("n/a");
            return 1;
        }
        int a[m][n];
        float b = 0;
        for (int i = 0; i < m; i++)
            for (int j = 0; j < n; j++) {
                if (scanf("%f", &b) == 1 && (int)b == b)
                    a[i][j] = (int)b;
                else {
                    printf("n/a");
                    return 1;
                }
            }
        for (int i = 0; i < m; i++) {
            for (int j = 0; j < n; j++) {
                if (j != n - 1)
                    printf("%d ", a[i][j]);
                else
                    printf("%d", a[i][j]);
            }
            if (i != m - 1) printf("\n");
        }
    } else {
        int **a = NULL;
        if (c == 2) {
            if (f2(a)) {
                printf("n/a");
                return 1;
            }
        }
        if (c == 3) {
            if (f3(a)) {
                printf("n/a");
                return 1;
            }
        }
        if (c == 4) {
            if (f4(a)) {
                printf("n/a");
                return 1;
            }
        }
    }
    return 0;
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

int f2(int **a) {
    int m, n;
    if (scanf("%d %d", &m, &n) != 2) return 1;
    a = malloc(m * n * sizeof(int) + m * sizeof(int *));
    int *ptr = (int *)(a + m);
    for (int i = 0; i < m; i++) a[i] = ptr + i * n;
    if (input(a, m, n)) {
        free(a);
        return 1;
    }

    output(a, m, n);
    free(a);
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

int f3(int **a) {
    int m, n;
    if (scanf("%d %d", &m, &n) != 2) return 1;
    a = malloc(m * sizeof(int *));
    for (int i = 0; i < m; i++) a[i] = malloc(n * sizeof(int));
    if (input(a, m, n)) {
        for (int i = 0; i < m; i++) free(a[i]);
        free(a);
        return 1;
    }
    output(a, m, n);
    for (int i = 0; i < m; i++) free(a[i]);
    free(a);
    return 0;
}

int f4(int **a) {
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
    output(a, m, n);
    free(ptr);
    free(a);
    return 0;
}