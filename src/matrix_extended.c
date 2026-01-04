#include <stdio.h>
#include <stdlib.h>
#define MAX 100

int input(int **a, int m, int n);
int f2(int **a);
int f3(int **a);
int f4(int **a);
void f2n(int **a, int m, int n);
void output2(int **a, int m, int n);
void output1(int *a, int n);

int main() {
    int n, m, c;
    char ch;
    if (scanf("%d%c", &c, &ch) != 2 || c > 3 || c < 1 || ch != '\n') {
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
    output2(a, m, n);
    printf("\n");
    f2n(a, m, n);
    free(a);
    return 0;
}

void output2(int **a, int m, int n) {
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
    output2(a, m, n);
    printf("\n");
    f2n(a, m, n);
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
    output2(a, m, n);
    printf("\n");
    f2n(a, m, n);
    free(ptr);
    free(a);
    return 0;
}

void f2n(int **a, int m, int n) {
    int *max = calloc(m, sizeof(int));
    for (int i = 0; i < m; i++) {
        max[i] = a[i][0];
        for (int j = 0; j < n; j++) {
            if (a[i][j] > max[i]) {
                max[i] = a[i][j];
            }
        }
    }
    output1(max, m);
    printf("\n");
    free(max);
    int *min = calloc(m, sizeof(int));
    for (int i = 0; i < n; i++) {
        min[i] = a[0][i];
        for (int j = 0; j < m; j++) {
            if (a[j][i] < min[i]) {
                min[i] = a[j][i];
            }
        }
    }
    output1(min, n);
    free(min);
}

void output1(int *a, int n) {
    for (int *p = a; p - a < n; p++) {
        if (p - a != n - 1)
            printf("%d ", *p);
        else
            printf("%d", *p);
    }
}