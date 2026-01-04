#include <stdio.h>
#include <stdlib.h>

int input(int **matrix, int *m, int *n);
void output(int **matrix, int m, int n);
void sum(int **matrix_first, int n_first, int m_first, int **matrix_second, int **matrix_result);
void transpose(int **matrix, int m, int n);
void mul(int **matrix_first, int m_first, int **matrix_second, int **matrix_result, int n_result,
         int m_result);
void delete (int **a, int m);

int main() {
    int n, m, **a = NULL, c;
    char ch;
    if (scanf("%d%c", &c, &ch) != 2 || c > 3 || c < 1 || ch != '\n') {
        printf("n/a");
        return 1;
    }
    if (scanf("%d %d%c", &m, &n, &ch) != 3 || ch != '\n') {
        printf("n/a");
        return 1;
    }
    a = calloc(m, sizeof(int *));
    for (int i = 0; i < m; i++) a[i] = calloc(n, sizeof(int));
    if (input(a, &m, &n)) {
        printf("n/a");
        delete (a, m);
        return 1;
    }
    if (c == 1) {
        int **b = NULL, m1, n1, **result = NULL;
        if (scanf("%d %d%c", &m1, &n1, &ch) != 3 || ch != '\n') {
            printf("n/a");
            delete (a, m);
            return 1;
        }
        if (m != m1 && n != n1) {
            printf("n/a");
            delete (a, m);
            return 1;
        }
        b = calloc(m, sizeof(int *));
        for (int i = 0; i < m; i++) b[i] = calloc(n, sizeof(int));
        if (input(b, &m, &n)) {
            printf("n/a");
            delete (a, m);
            delete (b, m);
            return 1;
        }
        result = calloc(m, sizeof(int *));
        for (int i = 0; i < m; i++) result[i] = calloc(n, sizeof(int));
        sum(a, m, n, b, result);
        output(result, m, n);
        delete (b, m);
        delete (result, m);
    }
    if (c == 2) {
        int **b = NULL, m1, n1, **result = NULL;
        if (scanf("%d %d%c", &m1, &n1, &ch) != 3 || ch != '\n') {
            printf("n/a");
            delete (a, m);
            return 1;
        }
        if (n != m1) {
            printf("n/a");
            delete (a, m);
            return 1;
        }
        b = calloc(m1, sizeof(int *));
        for (int i = 0; i < m1; i++) b[i] = calloc(n1, sizeof(int));
        if (input(b, &m1, &n1)) {
            printf("n/a");
            delete (a, m);
            delete (b, m1);
            printf("FF");
            return 1;
        }
        result = calloc(m, sizeof(int *));
        for (int i = 0; i < m; i++) result[i] = calloc(n1, sizeof(int));
        mul(a, n, b, result, m, n1);
        output(result, m, n1);
        delete (b, m1);
        delete (result, m);
    }
    if (c == 3) {
        transpose(a, m, n);
    }
    delete (a, m);
    return 0;
}

int input(int **matrix, int *m, int *n) {
    float c = 0;
    for (int i = 0; i < *m; i++)
        for (int j = 0; j < *n; j++) {
            if (scanf("%f", &c) == 1 && (int)c == c)
                matrix[i][j] = (int)c;
            else
                return 1;
        }
    return 0;
}

void mul(int **matrix_first, int m_first, int **matrix_second, int **matrix_result, int n_result,
         int m_result) {
    for (int i = 0; i < n_result; i++)
        for (int j = 0; j < m_result; j++)
            for (int k = 0; k < m_first; k++) matrix_result[i][j] += matrix_first[i][k] * matrix_second[k][j];
}

void sum(int **matrix_first, int n_first, int m_first, int **matrix_second, int **matrix_result) {
    for (int i = 0; i < n_first; i++) {
        for (int j = 0; j < m_first; j++) {
            matrix_result[i][j] = matrix_first[i][j] + matrix_second[i][j];
        }
    }
}

void output(int **matrix, int m, int n) {
    for (int i = 0; i < m; i++) {
        for (int j = 0; j < n; j++) {
            if (j != n - 1)
                printf("%d ", matrix[i][j]);
            else
                printf("%d", matrix[i][j]);
        }
        if (i != m - 1) printf("\n");
    }
}

void delete (int **a, int m) {
    for (int i = 0; i < m; i++) free(a[i]);
    free(a);
}

void transpose(int **matrix, int m, int n) {
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++) {
            if (j != m - 1)
                printf("%d ", matrix[j][i]);
            else
                printf("%d", matrix[j][i]);
        }
        if (i != n - 1) printf("\n");
    }
}