#pragma once

#include <stdio.h>
#include <math.h>
#include <stdint.h>
#include <stdlib.h>
#include <limits.h>
#include <string.h>

typedef struct Matice {
    int** matice;
    int dimenzeMatice[2];
}Matice;

typedef struct DoubleMatice {
    double** matice;
    int dimenzeMatice[2];
}DoubleMatice;

static inline int getSignInt(int scalar) {
    unsigned int shift = (sizeof(scalar) * CHAR_BIT) - 1;
    if (((unsigned int)scalar >> shift) == 1) return -1;
    else return 1;
}

static inline int getSignDouble(double scalar) {
    uint64_t bits;
    memcpy(&bits, &scalar, sizeof(bits));
    unsigned int shift = (sizeof(bits) * CHAR_BIT) - 1; // znamenko
    if ((bits >> shift) == 1) return -1;
    else return 1;
}


#define GETSIZE(array) (sizeof(array) / sizeof(*(array)))
#define ABS_INT(value) (getSignInt(value) * (value))
#define ABS_DOUBLE(value) (getSignDouble(value) * (value))

static inline struct Matice* vytvorMatici(const int* prvky, const int* dimenzeMatice) {
    int row = *(dimenzeMatice);
    int col = *(dimenzeMatice + 1);

    struct Matice* sym = malloc(sizeof(struct Matice));
    if (sym == nullptr) return nullptr;

    (*sym).matice = malloc(row * sizeof(int*));
    for (int i = 0; i < row; i++) {
        *((*sym).matice + (int)i) = malloc(col * sizeof(int));
        for (int j = 0; j < col; j++) {
            *(*((*sym).matice + (int)i) + j) = *(prvky + (int)(i * col + j));
        }
    }

    *((*sym).dimenzeMatice) = row;
    *((*sym).dimenzeMatice + 1) = col;

    return sym;
}

static inline struct DoubleMatice* vytvorDoubleMatici(const double* prvky, const int* dimenzeMatice) {
    int row = *(dimenzeMatice);
    int col = *(dimenzeMatice + 1);

    struct DoubleMatice* sym = malloc(sizeof(struct DoubleMatice));
    if (sym == nullptr) return nullptr;

    (*sym).matice = malloc(row * sizeof(double*));
    for (int i = 0; i < row; i++) {
        *((*sym).matice + (int)i) = malloc(col * sizeof(double));
        for (int j = 0; j < col; j++) {
            *(*((*sym).matice + (int)i) + j) = *(prvky + (int)(i * col + j));
        }
    }

    *((*sym).dimenzeMatice) = row;
    *((*sym).dimenzeMatice + 1) = col;

    return sym;
}

static inline struct DoubleMatice* toDoubleMatrix(const struct Matice* matice) {
    if (matice == nullptr) return nullptr;

    int row = *((*matice).dimenzeMatice);
    int col = *((*matice).dimenzeMatice + 1);

    struct DoubleMatice* konverze = malloc(sizeof(struct DoubleMatice));
    if (konverze == nullptr) return nullptr;

    (*konverze).matice = malloc(row * sizeof(double*));
    for (int i = 0; i < row; i++) {
        *((*konverze).matice + i)= malloc(col * sizeof(double));
        for (int j = 0; j < col; j++) {
            *(*((*konverze).matice + i) + j) = (double)*(*((*matice).matice + i) + j);
        }
    }

    *((*konverze).dimenzeMatice) = row;
    *((*konverze).dimenzeMatice + 1) = col;

    return konverze;
}


static inline double soucetMimoDiagonaly(const struct Matice* matice, int i, const double* x) {
    int row = *((*matice).dimenzeMatice);
    int col = *((*matice).dimenzeMatice + 1);
    double sum = 0;
    (void)row;

    for(int j = 0; j < col; j++) {
            if(i == j) continue;
            if (x == nullptr) sum += ABS_INT(*((*(*matice).matice + i ) + j));
            else sum += *((*(*matice).matice + i ) + j) * *(x + (int)(j));
    }

    return sum;
}

static inline bool jeDiagonalneDominantni(const struct Matice* matice) {
    if (matice == nullptr) return false;

    int row = *((*matice).dimenzeMatice);
    int col = *((*matice).dimenzeMatice + 1);

    if (row <= 0 || col <= 0 || row != col) return false;

    bool vysledek = true;

    for (int i = 0; i < row; i++) {
        int soucet = 0;
        for (int j = 0; j < col; j++) {
            if (i == j) continue;
            soucet += ABS_INT(*(*((*matice).matice + i) + j));
        }
        int diag = ABS_INT(*(*((*matice).matice + i) + i));
        bool radek_splnuje = diag > soucet;
        if (!radek_splnuje) {
            vysledek = false;
        }

        printf("  radek %d: |a_%d%d| = %d > %d -> %s\n",
               i + 1, i + 1, i + 1, diag, soucet, radek_splnuje ? "true" : "false");
    }

    return vysledek;
}


static inline int minusVektorPraveStrany(const struct Matice* matice, const double* aprox_x, double* vektor_B) {
    if(vektor_B == nullptr) return 1;
    if(aprox_x == nullptr) return 1;
    int sizeVektor_B = *((*matice).dimenzeMatice);
    if(sizeVektor_B != *((*matice).dimenzeMatice)) return 1;
    for(int i = 0; i < sizeVektor_B; i++) {
        double soucet = soucetMimoDiagonaly(matice, i, aprox_x);
        *(vektor_B + (int)i) -= soucet;
    }
    return 0;
}

static inline double* vypocitejNoveX(
    const struct Matice* matice_A,
    const struct Matice* matice_B,
    const double* X ) {

    if (*((*matice_B).dimenzeMatice) != *((*matice_A).dimenzeMatice)) return nullptr;

    double* x = calloc((int)*((*matice_B).dimenzeMatice), sizeof(double));
    for (int i = 0; i < *((*matice_B).dimenzeMatice); i++) {
        for (int j = 0; j < *((*matice_B).dimenzeMatice); j++) {
            double s = soucetMimoDiagonaly(matice_A, i, X);
            *(x + i) = (double)(*(*((*matice_B).matice + i)) - s) / (double)*(*((*matice_A).matice + i) + i);
        }
    }

    return x;
}

static inline double* jacobihoIteracniMetoda(
    struct Matice* matice_A,
    struct Matice* matice_B,
    const float* aprox_x,
    int max_iterace
) {
    int n = *((*matice_B).dimenzeMatice);

    double* X = calloc(n, sizeof(double));
    for (int i = 0; i < n; i++) *(X + (int)i) = (aprox_x != nullptr) ? (double)*(aprox_x + i) : 0.0;
    double* nove_aprox_x = calloc(n , sizeof(double));
    double* vysledky = calloc((size_t)max_iterace * n, sizeof(double));

    for(int step = 0; step < max_iterace; step++){

        free(nove_aprox_x);
        nove_aprox_x = vypocitejNoveX(matice_A, matice_B, X);
        if (nove_aprox_x == nullptr) { free(X); free(vysledky); return nullptr; }

        for (int i = 0; i < n; i++) {
            *(X + (int)i) = *(nove_aprox_x + (int)i);
            *(vysledky + (int)(step * n + i)) = *(nove_aprox_x + (int)i);
        }
    }

    free(X);
    free(nove_aprox_x);
    return vysledky;
}


static inline struct DoubleMatice* gaussSeidel(
    const struct Matice* matice_A,
    const struct Matice* matice_B,
    const float* aprox_x,
    int max_iterace) {
    int n = *((*matice_B).dimenzeMatice);

    double** X = malloc(sizeof(double*) * max_iterace); // vypocitane vysledky
    for (int i = 0; i < max_iterace; i++) {
        *(X + (int)i) = calloc(n, sizeof(double));
    }

    double* vysledky = calloc((size_t)max_iterace * n, sizeof(double));

    for (int _i = 0; _i < max_iterace; _i++) {
        double* X_nove = calloc(n, sizeof(double));
        for (int k = 0; k < n; k++) {
            if (_i == 0) *(X_nove + (int)k) = (aprox_x != nullptr) ? (double)*(aprox_x + k) : 0.0;
            else *(X_nove + (int)k) = *(*(X + (_i - 1)) + k);
        }

        for (int j = 0; j < n; j++) {
            double s = soucetMimoDiagonaly(matice_A, j, X_nove);
            *(X_nove + j) = ((double)**((*matice_B).matice + j) - s) / *(*((*matice_A).matice + j) + j);
            *(*(X + _i) + j) = *(X_nove + (int)j);
            *(vysledky + (int)(_i * n + j)) = *(*(X + _i) + j);
        }

        free(X_nove);
    }

    struct DoubleMatice* vysledkova_matice = vytvorDoubleMatici(vysledky, (const int[]){max_iterace, n});

    for (int i = 0; i < max_iterace; i++) free(*(X + (int)i));
    free(X);
    free(vysledky);

    return vysledkova_matice;
}



static inline void tiskMatice(const struct Matice* matice) {
    if (matice == nullptr) exit(1);
    int row = *((*matice).dimenzeMatice);
    int col = *((*matice).dimenzeMatice + 1);
    printf("[ \n");
    for(int i = 0; i < row; i++) {
        for(int j = 0; j < col; j++) {
            printf("%d ", *(*((*matice).matice + i) + j));
        }
        printf("\n");
    }
    printf("\n ]");

}

static inline int tiskDoubleMatice(const struct DoubleMatice* matice) {
    if (matice == nullptr) return 1;
    int row = *((*matice).dimenzeMatice);
    int col = *((*matice).dimenzeMatice + 1);
    printf("[ \n");

    for(int i = 0; i < row; i++) {
        for(int j = 0; j < col; j++) {
            printf("%lf ", (*(*(*matice).matice + i ) + j));
                for (int i = 0; i < row; i++) free(*((*matice).matice + i));
        }
        printf("\n");
    }

    printf("\n ]");
    return 0;
}

inline static void konec(struct Matice* matice) {
    if (!matice) return;
    int row = *((*matice).dimenzeMatice);

    for (int i = 0; i < row; i++) free(*((*matice).matice + i));

    free((*matice).matice);
    free(matice);
}

static inline void konecDouble(struct DoubleMatice* matice) {
    if (!matice) return;
    int row = *((*matice).dimenzeMatice);

    for (int i = 0; i < row; i++) free(*((*matice).matice + i));

    free((*matice).matice);
    free(matice);
}
