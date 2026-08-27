/*
Nombre: Kathia Rangel Pompa.
Fecha: 13 de Octubre de 2024.

Programa que calcula los k valores propios más pequeños en magnitud de una matriz A 
mediante el método de iteración de sub-espacio.
*/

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

//Encontrar los k valores propios mas PEQUENOS mediante el método del subespacio
void subespacio(int n, double **A, int k, double *eigenvalues, double **eigenvectors, int MAX_ITER, double TOL) {
    // Inicializar matrices
    double **V = genMatriz_double(n, k);
    double **Q = genMatriz_double(n, k);
    for(int i = 0; i < n; i++) {
        for(int j = 0; j < k; j++) {
            V[i][j] = (double)rand() / RAND_MAX;
            Q[i][j] = V[i][j];
        }
    }

    double **L = genMatriz_double(n, n);
    double **U = genMatriz_double(n, n);
    Crout(n, A, L, U); // Factorización LU de A

    // Inicializar matrices Z y Y en ceros
    double **Z = genMatriz_double(n, k);
    double **Y = genMatriz_double(k, k);


    // Iteración de subespacio
    double *col_Q = genVector_double(n);
    double *col_Z = genVector_double(n);
    for(int iter = 0; iter < MAX_ITER; iter++) {

        // Para cada uno de los k vectores del subespacio (columna j de Q),
        // resolvemos A*z_j = q_j extrayendo la columna j como vector de
        // longitud n, ya que Q y Z se almacenan como (n filas x k columnas).
        for(int j = 0; j < k; j++) {
            for(int i = 0; i < n; i++)
                col_Q[i] = Q[i][j];

            resuelve(n, L, U, col_Q, col_Z);

            for(int i = 0; i < n; i++)
                Z[i][j] = col_Z[i];
        }

        // Descomposición QR de Z
        QR(n, k, Z, Q, Y);

        // Calcular Y = Q^T * Z
        for(int i = 0; i < k; i++) {
            for(int j = 0; j < k; j++) {
                Y[i][j] = 0.0;
                for(int l = 0; l < n; l++) {
                    Y[i][j] += Q[l][i] * Z[l][j];
                }
            }
        }

        // Verificar convergencia
        double error = 0.0;
        for(int i = 0; i < k; i++) {
            double new_eigenvalue = 1.0 / Y[i][i];
            error += fabs(new_eigenvalue - eigenvalues[i]);
            eigenvalues[i] = new_eigenvalue;
        }
        if(error < TOL) break;
    }
    free(col_Q);
    free(col_Z);

    // Guardar los vectores propios
    for(int i = 0; i < n; i++) {
        for(int j = 0; j < k; j++) {
            eigenvectors[i][j] = Q[i][j];
        }
    }

    // Liberar memoria
    for(int i = 0; i < n; i++) {
        free(V[i]);
        free(Z[i]);
        free(Q[i]);
        free(L[i]);
        free(U[i]);
        if(i < k)
            free(Y[i]);
    }
    free(V);
    free(Q);
    free(Z);
    free(Y);
    free(L);
    free(U);
}


int main(int argc, char **argv) {
    //Declaramos valores para guardar el tamaño de la matriz y el vector
    int n, m;

    double **matriz = leerMatriz_txt(argv[1], &n, &m);
    double *eigenvalores = genVector_double(6);
    double **eigenvectores = genMatriz_double(n, 6);

    int MAX_ITER = 10000;
    double tol = 1e-8;
    subespacio(n, matriz, 6, eigenvalores, eigenvectores, MAX_ITER, tol);

    escribirVector_txt("eigenvalores.txt", eigenvalores, 6);
    printf("Valores propios guardados en eigenvalores.txt\n");

    for(int i = 0; i < n; i++) {
        free(matriz[i]);
        free(eigenvectores[i]);
    }
    free(matriz);
    free(eigenvalores);
    free(eigenvectores);
    return 0;
}