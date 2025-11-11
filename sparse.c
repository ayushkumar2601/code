#include <stdio.h>
#include <stdlib.h>

typedef struct { int r, c, v; } Triplet;

Triplet* toSparse(int **a, int m, int n, int *nz) {
    int i, j, k = 1;
    for (i = 0; i < m; i++) for (j = 0; j < n; j++) if (a[i][j]) (*nz)++;
    Triplet *s = malloc(((*nz) + 1) * sizeof(Triplet));
    s[0].r = m; s[0].c = n; s[0].v = *nz;
    for (i = 0; i < m; i++) for (j = 0; j < n; j++) if (a[i][j])
        s[k++] = (Triplet){i, j, a[i][j]};
    return s;
}

Triplet* transpose(Triplet *s) {
    int i, j, k = 1;
    Triplet *t = malloc((s[0].v + 1) * sizeof(Triplet));
    t[0] = (Triplet){s[0].c, s[0].r, s[0].v};
    for (i = 0; i < s[0].c; i++)
        for (j = 1; j <= s[0].v; j++)
            if (s[j].c == i) t[k++] = (Triplet){s[j].c, s[j].r, s[j].v};
    return t;
}

void print(Triplet *s) {
    printf("\nRow Col Val\n");
    for (int i = 0; i <= s[0].v; i++)
        printf("%d   %d   %d\n", s[i].r, s[i].c, s[i].v);
}

int main() {
    int m, n, i, j, nz = 0; 
    printf("Enter rows & cols: ");
    scanf("%d%d", &m, &n);
    int **a = malloc(m * sizeof(int*));
    for (i = 0; i < m; i++) a[i] = malloc(n * sizeof(int));
    printf("Enter matrix:\n");
    for (i = 0; i < m; i++) for (j = 0; j < n; j++) scanf("%d", &a[i][j]);

    Triplet *s = toSparse(a, m, n, &nz);
    Triplet *t = transpose(s);
    printf("\nSparse Matrix:"); print(s);
    printf("\nTranspose:"); print(t);

    int normal = m * n * sizeof(int), sparse = (nz + 1) * 3 * sizeof(int);
    printf("\nNormal: %d bytes, Sparse: %d bytes\n", normal, sparse);
    printf("%s\n", sparse < normal ? "Triplet is advantageous." : "Triplet is NOT advantageous.");

    return 0;
}
