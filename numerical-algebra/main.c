#include "mathHelpers.h"

int main() {
    float X0[] = {0.0f, 0.0f, 0.0f};
    const int iteraci = 6;

    struct Matice* A = vytvorMatici((const int[]){10, 1, 0, 1, 4, -1, 1, 2, -8}, (const int[]){3,3});
    struct Matice* B = vytvorMatici((const int[]){ 11, 6, 11 }, (const int[]) {3, 1});
    if (A == nullptr || B == nullptr) {
        konec(A);
        konec(B);
        return 1;
    }
    int n = *((*A).dimenzeMatice);

    printf("Matice A:\n");
    tiskMatice(A);

    printf("\n\nOvereni ostre radkove diagonalni dominance:\n");
    bool dd = je_diagonalne_dominantni(A);
    printf("Matice je diagonalne dominantni: %s\n", dd ? "true" : "false");
    if (!dd) {
        konec(A);
        konec(B);
        return 1;
    }

    double* J = JacobihoIteracniMetoda(A, B, X0, nullptr, iteraci);
    printf("\nJacobiova metoda:\n");
    for (int k = 0; k < iteraci; k++) {
        printf("  X(%d) = (", k + 1);
        for (int i = 0; i < n; i++) printf("%s%.6f", i ? "; " : "", J[k * n + i]);
        printf(")\n");
    }
    free(J);

    struct DoubleMatice* G = gauss_seidel(A, B, X0, iteraci);
    printf("\nGaussova-Seidelova metoda:\n");
    for (int k = 0; k < iteraci; k++) {
        printf("  X(%d) = (", k + 1);
        for (int i = 0; i < n; i++) printf("%s%.6f", i ? "; " : "", G->matice[k][i]);
        printf(")\n");
    }

    konecDouble(G);
    konec(A);
    konec(B);
    return 0;
}
