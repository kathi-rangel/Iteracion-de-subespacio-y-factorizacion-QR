/*
Nombre: Kathia Rangel Pompa.
Fecha: 13 de Octubre de 2024.

Resolver el sistema Ax = b mediante el uso de la factorización QR.
*/

//Resuelve Ax = b mediante QR

#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include "tools.h"

void QR(int rows, int cols, double **A, double **Q, double **R) {
    // Inicializar Q
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            Q[i][j] = A[i][j];
        }
    }

    // Algoritmo de Gram-Schmidt
    for (int k = 0; k < cols; k++) {
        double norm = 0.0;
        for (int i = 0; i < rows; i++) {
            norm += Q[i][k] * Q[i][k];
        }
        norm = sqrt(norm);
        R[k][k] = norm;
        for (int i = 0; i < rows; i++) {
            Q[i][k] /= norm;
        }
        for (int j = k + 1; j < cols; j++) {
            double dot = 0.0;
            for (int i = 0; i < rows; i++) {
                dot += Q[i][k] * Q[i][j];
            }
            R[k][j] = dot;
            for (int i = 0; i < rows; i++) {
                Q[i][j] -= dot * Q[i][k];
            }
        }
    }
}

void solveQR(int rows, int cols, double **Q, double **R, double *b, double *x) {
    double Qtb[rows];
    // Calcular Q^T * b
    for (int i = 0; i < cols; i++) {
        Qtb[i] = 0.0;
        for (int j = 0; j < rows; j++) {
            Qtb[i] += Q[j][i] * b[j];
        }
    }

    // Resolver Rx = Q^Tb
    for (int i = cols - 1; i >= 0; i--) {
        x[i] = Qtb[i];
        for (int j = i + 1; j < cols; j++) {
            x[i] -= R[i][j] * x[j];
        }
        x[i] /= R[i][i];
    }
}

int main(int argc, char **argv) {
    //Declaramos valores para guardar el tamaño de la matriz y el vector
    int n, m, l;

    //Se llama a las funciones para leer los archivos
    double **matriz = leerMatriz_txt(argv[1], &n, &m);
    double *vector = leerVector_txt(argv[2], &l);

    double **Q = genMatriz_double(n, n);
    double **R = genMatriz_double(n, n);
    double *sol = genVector_double(n);

    QR(n, m, matriz, Q, R);
    solveQR(n, m, Q, R, vector, sol);

    escribirVector_txt("sol.txt", sol, n);
    printf("Solución guardada en sol.txt\n");

    for(int i=0; i<n; i++) {
        free(matriz[i]);
        free(Q[i]);
        free(R[i]);
    }
    free(matriz);
    free(Q);
    free(R);
    free(sol);
    free(vector);
    
    return 0;
}