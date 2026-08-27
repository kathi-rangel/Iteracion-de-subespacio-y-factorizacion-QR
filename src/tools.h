/*
22 de Septiembre de 2024.
Kathia Rangel Pompa.

Librería para funciones de matrices y vectores.
*/

#include <stdlib.h>
#include <stdio.h>
#include <math.h>


#ifndef TOOLS_H
#define TOOLS_H

/*Memoria dinamica*/
double **genMatriz_double(int nRows, int nCols);
double *genVector_double(int nElements);

/*Lectura de archivos*/
double **leerMatriz_txt(char *fileName, int *nRows, int *nCols);
double *leerVector_txt(char *fileName, int *nElements);

/*Escritura de archivos*/
void escribirMatriz_txt(char *fileName, double **matriz, int nRows, int nCols);
void escribirVector_txt(char *fileName, double *vector, int nElements);

/*Imprimir en terminal*/
void imprimeMatriz(double **matriz, int nRows, int nCols);
void imprimeVector(double *vector, int nElements);

/*Operaciones de vectores*/
double *sumaVector(int nElements, double *vector1, double *vector2);
double *restaVector(int nElements, double *vector1, double *vector2);
double normaVector(int nElements, double *vector);
double normaInfinito(int nElements, double *vector);
double productoPunto(int nElements, double *vector1, double *vector2);
double** productoExterno(int nElements, double *vector); 

/*Operaciones de matrices*/
double **matrizIdentidad(int n);
double **copiarMatriz(double **A, int nRows, int nCols);
double *matrizXvector(int n, double **matriz, double *vector);
double **productoMatriz(double **matriz1, double **matriz2, int n);
double **transpuestaMatriz(double **matriz, int nRows, int nCols);
double normaFrobenius(double **A, int nRows, int nCols);

/*Resolver sistemas de ecuaciones lineales*/
double *diagonal(int n, double **A, double *b);
double *triangularSuperior(int n, double **A, double *b);
double *triangularInferior(int n, double **A, double *b);
double *eliminacionGaussiana(int n, double **A, double *b);
void resuelve(int n, double **L, double **U, double *b, double *x);
double *resuelveCrout(int n, double **L, double **U, double *b);
double *resuelveLDLT(double **L, double **D, double **L_T, double *b, int n);
double *Gauss_Seidel(int n, double **A, double *b, double TOL, int MAX_ITER);
double *Jacobi(int n, double **A, double *b, double TOL, int MAX_ITER);

/*Factorización de matrices*/
void Crout(int n, double **A, double **L, double **U);
double **Cholesky_LLT(int n, double **matriz);
void Cholesky_LDLT(int n, double **A, double **L, double **D);

/*Vectores y valores propios*/

/*
    double **eigenvectores = genMatriz_double(3,n);
    double *k_eigenvalores = metodoPotencia(3, n, matriz, eigenvectores, tol, max_iter);
*/
double *metodoPotencia(int k_val, int n, double **A, double **eigenvectores, double TOL, int MAX_ITER);

/*
    double **eigenvectores = genMatriz_double(3,n);
    double *eigenvalor = metodoPotenciaInversa(3, n, matriz, eigenvectores, tol, max_iter);
*/
double *metodoPotenciaInversa(int k_val, int n, double **A, double **eigenvectores, double TOL, int MAX_ITER);

/*
    double **eigenvectores = genMatriz_double(n,n);
    double *eigenvalores = genVector_double(n);
*/
void eigenJacobi(int n, double **A, double *eigenvalues, double **eigenvectors, double TOL, int MAX_ITER);

/*Ecuación de calor*/
double *Ec_Calor(double Q, double K, double phi_0, double phi_n, double l, int n);

#endif