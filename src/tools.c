/*
22 de Septiembre de 2024.
Kathia Rangel Pompa.

Funciones para manejo de matrices y vectores.
*/

#include "tools.h"

//GENERAR MATRICES Y VECTORES CON MEMORIA DINÁMICA

// Generacion de matriz de doble precision
double **genMatriz_double(int nRows, int nCols) {
    // Se solicita espacio para la matriz
    double **matriz, *temp;
    matriz = (double **)malloc(nRows * sizeof(double *)); // Espacio para los apuntadores

    // Se verifica que exista espacio
    if(matriz == NULL) {
        printf("Error de asignacion de memoria.\n");
        return NULL;
    }

    // Solicitamos la memoria contigua
    for(int i=0; i<nRows; i++) {
        temp = (double *)calloc(nCols, sizeof(double));
        // Se verifica que exista espacio
        if(temp == NULL) {
            printf("Error de asignacion de memoria.\n");
            free(matriz); // Liberacion de memoria en caso de error
            return NULL;
        }
        matriz[i] = temp;
    }

    // Retornando la matriz
    return matriz;
}


// Generacion de vector de doble precision
double *genVector_double(int nElements) {
    // Se solicita espacio para el vector
    double *vector;
    vector = (double *)calloc(nElements, sizeof(double)); // Uso de calloc para inicializar a 0

    // Se verifica que exista espacio
    if (vector == NULL) {
        printf("Error de asignacion de memoria.\n");
        return NULL;
    }

    // Retornando el vector
    return vector;
}


//LECTURA DE MATRICES Y VECTORES

// Lectura de matriz desde archivo de texto
double **leerMatriz_txt(char *fileName, int *nRows, int *nCols) {
    // Se accede al archivo en modo de lectura
    FILE *file = fopen(fileName, "r");

    // Verificar si el archivo se abrio correctamente
    if (file == NULL) {
        printf("No se pudo abrir el archivo.\n");
        return NULL;
    }

    // Se leen las dimensiones de la matriz
    fscanf(file, "%d %d", nRows, nCols);

    // Se solicita espacio para la matriz
    double **matriz = genMatriz_double(*nRows, *nCols); // Se usan los valores desreferenciados

    // Verificar si la matriz se asigno correctamente
    if (matriz == NULL) {
        fclose(file);
        return NULL;
    }

    // Rellenando la matriz
    for(int i = 0; i < *nRows; i++) {
        for(int j = 0; j < *nCols; j++) {
            fscanf(file, "%lf", &matriz[i][j]);
        }
    }

    fclose(file);
    
    return matriz;
}


// Lectura de vector desde archivo de texto
double *leerVector_txt(char *fileName, int *nElements) {
    // Se accede al archivo en modo de lectura
    FILE *file = fopen(fileName, "r");

    // Verificar si el archivo se abrio correctamente
    if (file == NULL) {
        printf("No se pudo abrir el archivo.\n");
        return NULL;
    }

    // Se lee la cantidad de elementos del vector
    fscanf(file, "%d", nElements);

    // Se solicita espacio para el vector
    double *vector = genVector_double(*nElements);

    // Verificar si el vector se asigno correctamente
    if (vector == NULL) {
        fclose(file);
        return NULL;
    }

    // Rellenando el vector
    for (int i = 0; i < *nElements; i++) {
        fscanf(file, "%lf", &vector[i]);
    }

    fclose(file);
    
    return vector;
}


//ESCRITURA DE MATRICES Y VECTORES

// Escritura de matriz en archivo de texto
void escribirMatriz_txt(char *fileName, double **matriz, int nRows, int nCols){
    // Se abre el archivo en modo de escritura
    FILE *file = fopen(fileName, "w");

    // Verificar si el archivo se abrio correctamente
    if(file == NULL){
        printf("No se pudo abrir el archivo para escritura.\n");
        return;
    }

    // Escribimos las dimensiones de la matriz en el archivo
    fprintf(file, "%d %d\n", nRows, nCols);

    // Escribimos los elementos de la matriz
    for(int i = 0; i < nRows; i++){
        for(int j = 0; j < nCols; j++){
            fprintf(file, "%lf ", matriz[i][j]);
        }
        fprintf(file, "\n"); // Nueva linea al final de cada fila
    }

    // Cerramos el archivo
    fclose(file);
}


// Escritura de vector en archivo de texto
void escribirVector_txt(char *fileName, double *vector, int nElements){
    // Se abre el archivo en modo de escritura
    FILE *file = fopen(fileName, "w");

    // Verificar si el archivo se abrio correctamente
    if(file == NULL){
        printf("No se pudo abrir el archivo para escritura.\n");
        return;
    }

    // Escribimos el numero de elementos en el archivo
    fprintf(file, "%d\n", nElements);

    // Escribimos los elementos del vector
    for(int i = 0; i < nElements; i++){
        fprintf(file, "%lf\n", vector[i]);
    }

    // Cerramos el archivo
    fclose(file);
}


//IMPRIMIR MATRICES Y VECTORES EN TERMINAL

// Imprimir matriz en la terminal
void imprimeMatriz(double **matriz, int rows, int cols){

    for(int i=0; i<rows; i++) {
        for(int j=0; j<cols; j++) {
            printf("%4lf", matriz[i][j]);
        }
        printf("\n");
    }

}

// Imprimir vector en terminal
void imprimeVector(double *vector, int n){

    for(int i=0; i<n; i++){
        printf("%4lf", vector[i]);
    }
    printf("\n");

}


//OPERACIONES DE MATRICES Y VECTORES

// Suma de dos vectores
double *sumaVector(int n, double *v1, double *v2) {
    double *resul = genVector_double(n);

    for(int i=0; i<n; i++) {
        resul[i] = v1[i] + v2[i];
    }

    return resul;
}

// Resta de dos vectores
double *restaVector(int n, double *v1, double *v2) {
    double *resul = genVector_double(n);

    for(int i=0; i<n; i++) {
        resul[i] = v1[i] - v2[i];
    }

    return resul;
}

// Norma euclidiana de un vector
double normaVector(int n, double *v) {
    double suma = 0;

    for(int i=0; i<n; i++) {
        suma += v[i]*v[i];
    }

    return sqrt(suma);
}

//Norma infinito de un vector
double normaInfinito(int n, double *vector) {
    double max = fabs(vector[0]);
    for (int i = 1; i < n; i++) {
        if (fabs(vector[i]) > max) {
            max = fabs(vector[i]);
        }
    }
    return max;
}

// Producto punto entre vectores
double productoPunto(int n, double *v1, double *v2) {
    double resul = 0;

    for(int i=0; i<n; i++)
        resul += v1[i] * v2[i];

    return resul;
}

// Producto externo vv^T
double** productoExterno(int n, double *v) {
    // Crear una matriz dinámica de tamaño n x n
    double** result = genMatriz_double(n, n);

    // Calcular el producto externo v * v^T
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            result[i][j] = v[i] * v[j];
        }
    }

    return result;
}

//Matriz identidad
double **matrizIdentidad(int n) {
    double **result = genMatriz_double(n, n);

    for(int i=0; i<n; i++) {
        for(int j=0; j<n; j++) {
            if(i == j)
                result[i][j] = 1.0;
            else
                result[i][j] = 0.0;

        }
    }

    return result;
}


//Copiar una matriz
double **copiarMatriz(double **A, int n, int m) {
    double **copia = genMatriz_double(n,m);

    for(int i=0; i<n; i++) {
        for(int j=0; j<m; j++) {
            copia[i][j] = A[i][j];
        }
    }

    return copia;
}

// Producto de matriz por vector
double *matrizXvector(int n, double **matriz, double *vector) {
    double *resul = genVector_double(n);

    for(int i=0; i<n; i++) {
        for(int j=0; j<n; j++)
            resul[i] += matriz[i][j] * vector[j]; 
    }

    return resul;
}

// Producto matriz por matriz
double **productoMatriz(double **A, double **B, int n) {
    //Genera la matriz resultante
    double **result = genMatriz_double(n,n);

    //Realiza la multiplicacion
    for(int i=0; i<n; i++) {
        for(int j=0; j<n; j++) {
            for(int r=0; r<n; r++)
                    result[i][j] += A[i][r] * B[r][j];
        }
    }

    //Devuelve la matriz
    return result;
}

// Transpuesta de una matriz
double **transpuestaMatriz(double **A, int nRows, int nCols) {
    //Genera la matriz transpuesta
    double **A_T = genMatriz_double(nCols,nRows);

    for(int i=0; i<nRows; i++)
        for(int j=0; j<nCols; j++)
            A_T[j][i] = A[i][j];
    
    return A_T;
}

// Norma de Frobenius de una matriz
double normaFrobenius(double **A, int nRows, int nCols) {
    double sum = 0.0;
    for (int i = 0; i < nRows; i++) {
        for (int j = 0; j < nCols; j++) {
            sum += A[i][j] * A[i][j];
        }
    }
    return sqrt(sum);
}


//RESOLVER SISTEMAS DE ECUACIONES LINEALES

// Matriz diagonal
double *diagonal(int n, double **A, double *b) {
    double *x = genVector_double(n);

    for(int i = 0; i < n; i++) {
        if( A[i][i] != 0)
            x[i] = b[i] / A[i][i];
    }

    return x;
}

// Matriz triangular superior
double *triangularSuperior(int n, double **A, double *b) {
    double *x = genVector_double(n);

    x[n-1] = b[n-1] / A[n-1][n-1];

    for(int i = n-2; i >= 0; i--) {
        double suma = 0;
        for(int j = n-1; j > i; j--)
            suma += A[i][j] * x[j];
        if( A[i][i] != 0 )
            x[i] = (b[i] - suma) / A[i][i];
    }

    return x;
}

// Matriz triangular inferior
double *triangularInferior(int n, double **A, double *b) {
    double *x = genVector_double(n);

    x[0] = b[0] / A[0][0];
    
    for(int i = 1; i < n; i++) {
        double suma = 0;
        for(int j = 0; j < i; j++)
            suma += A[i][j] * x[j];
        if( A[i][i] != 0 )
            x[i] = (b[i] - suma) / A[i][i];
    }

    return x;
}

// Resolver Ax = b con el método de Eliminación Gaussiana
double *eliminacionGaussiana(int n, double **A, double *b) {

    for(int i=0; i<n; i++) {
        A[i] = (double *)realloc(A[i], (n+1)*sizeof(double));
        A[i][n] = b[i];
    }

    for(int i=0; i<n-1; i++) {

        int p=i;
        for(int t=i; t<n; t++)
            if(A[t][i]!=0) {
                p = t;
                break;
            }
        if(A[p][i]==0) {
            printf("No existe solucion unica\n");
            return 0;
        }

        if(p!=i) {
            double *temp = A[i];
            A[i] = A[p];
            A[p] = temp;
        }

        for(int j=i+1; j<n; j++) {

            double m_ji = A[j][i]/A[i][i];

            for(int z=i; z<=n; z++)
                A[j][z] -= m_ji*A[i][z];
        }
    }
    if(A[n-1][n-1]==0){
        printf("No existe solucion unica\n");
        return NULL;
    }

    double *x = genVector_double(n);
    x[n-1] = A[n-1][n]/A[n-1][n-1];

    for(int i=n-2; i>=0; i--) {
        double suma = 0;
        for(int j=i+1; j<n; j++)
            suma += A[i][j]*x[j];
        x[i] = (A[i][n]-suma)/A[i][i];
    }

    return x;
}

// Resolver LUx = b
void resuelve(int n, double **L, double **U, double *b, double *x) {
    //Resolvemos Ly = b
    double *y = triangularInferior(n, L, b);

    //Resolvemos Ux = y;
    double *resul = triangularSuperior(n, U, y);

    for(int i=0; i<n; i++)
        x[i] = resul[i];

    free(y);
    free(resul);
}

// Resolver LUx = b
double *resuelveCrout(int n, double **L, double **U, double *b) {
    //Resolvemos Ly = b
    double *y = triangularInferior(n, L, b);

    //Resolvemos Ux = y;
    double *x = triangularSuperior(n, U, y);

    free(y);
    return x;
}

// Resolver LDLTx = b
double *resuelveLDLT(double **L, double **D, double **L_T, double *b, int n) {

    //Resolvemos primero Ly = b
    double *y = triangularInferior(n, L, b);

    //Ahora resolvemos Dz = y
    double *z = diagonal(n, D, b);


    //Resolvemos L_Tx = z
    double *x = triangularInferior(n, L_T, z);

    free(y);
    free(z);
    return x;
}

// Resolver Ax = b mediante el método de Gauss Seidel
double *Gauss_Seidel(int n, double **A, double *b, double tol, int N) {
    double *V0 = genVector_double(n); //Aproximación inicial (vector de ceros)
    double *V1 = genVector_double(n); //Vector solución
    double suma = 0;
    int k = 1;

    while(k <= N) {
        for(int i=0; i<n; i++){
            suma = 0;
            for(int j=0; j<n; j++){
                if( j < i )
                    suma += A[i][j] * V1[j];
                if( j > i )
                    suma += A[i][j] * V0[j];
            }
            V1[i] = (b[i] - suma) / A[i][i];
        }

        double *V = restaVector(n, V1, V0);
        if( (normaVector(n,V) / normaVector(n,V1)) < tol) {
            printf("Numero de iteraciones Gauss Seidel: %d\n", k);
            free(V);
            free(V0);
            return V1;
        }

        for(int i=0; i<n; i++)
            V0[i] = V1[i];
        
        free(V);
        k++;
    }

    free(V0);
    printf("Maximo numero de iteraciones alcanzado: %d\n", N);
    return V1;
}

// Resolver Ax = b mediante el método de Jacobi
double *Jacobi(int n, double **A, double *b, double tol, int N) {
    double *V0 = genVector_double(n); //Aproximación inicial (vector de ceros)
    double *V1 = genVector_double(n); //Vector solución
    double suma = 0;
    int k = 1;

    while(k <= N) {

        for(int i=0; i<n; i++) {
            suma = 0;
            for(int j=0; j<n; j++) {
                if( j != i )
                    suma += A[i][j] * V0[j];
            }
            V1[i] = (b[i] - suma) / A[i][i];
        }

        double *V = restaVector(n, V1, V0);
        if((normaVector(n,V) / normaVector(n,V1)) < tol) {
            printf("Numero de iteraciones Jacobi: %d\n", k);
            free(V);
            free(V0);
            return V1;
        }
        
        for(int i=0; i<n; i++)
            V0[i] = V1[i];
        
        free(V);
        k++;
    }

    free(V0);
    printf("Maximo numero de iteraciones alcanzado\n");
    return V1;
}


//FACTORIZACION DE MATRICES

// Factorizacion de Crout de la forma A = LU
void Crout(int n, double **A, double **L, double **U) {
    double suma;

    //Hacemos la diagonal de U igual a 1
    for(int i=0; i<n; i++)
        U[i][i] = 1.0;

    L[0][0] = A[0][0];  
    if (L[0][0] == 0) {
        printf("Factorizacion imposible.\n");
        return;
    }

    for (int j = 1; j < n; j++) {
        U[0][j] = A[0][j] / L[0][0];
        L[j][0] = A[j][0];
    }

    for (int i = 1; i < n - 1; i++) {
        suma = 0;
        for (int k = 0; k < i; k++) {
            suma += L[i][k] * U[k][i];
        }
        L[i][i] = A[i][i] - suma;

        if (L[i][i] == 0) {
            printf("Factorizacion imposible");
            return;
        }

        for (int j = i + 1; j < n; j++) {
            suma = 0;
            for (int k = 0; k < i; k++) {
                suma += L[i][k] * U[k][j];
            }
            U[i][j] = (A[i][j] - suma) / L[i][i];

            suma = 0;
            for (int k = 0; k < i; k++) {
                suma += L[j][k] * U[k][i];
            }
            L[j][i] = (A[j][i] - suma);
        }
    }

    suma = 0;
    for (int k = 0; k < n - 1; k++) {
        suma += L[n - 1][k] * U[k][n - 1];
    }
    L[n - 1][n - 1] = A[n - 1][n - 1] - suma;
    if (L[n - 1][n - 1] == 0) {
        printf("A es matriz singular.\n");
    }

}

// Factorización de Cholesky de la forma A = LL^T
double **Cholesky_LLT(int n, double **A) {
    double **L = genMatriz_double(n,n);
    double suma;

    for(int i=0; i<n; i++) {
        suma = 0;

        for(int k=0; k<i; k++)
            suma += L[i][k] * L[i][k];

        L[i][i] = sqrt(A[i][i] - suma);

        for(int j=i+1; j<n; j++) {
            suma = 0;

            for(int k=0; k<i; k++)
                suma += L[j][k] * L[i][k];

            L[j][i] = (A[j][i] - suma) / L[i][i];
        }
    }

    return L;
}

// Factorización de Cholesky de la forma A = LDL^T
void Cholesky_LDLT(int n, double **A, double **L, double **D) {
    double *v = (double *)calloc(n, sizeof(double));
    double suma;
    
    v[0] = A[0][0];
    D[0][0] = v[0];
    for(int i=1; i<n; i++)
        L[i][0] = A[i][0] / v[0];  
  
    for(int j=1; j<n; j++) {
        for(int i=0; i<j; i++)
            v[i] = L[j][i] * D[i][i];
        suma = 0;
        for(int i=0; i<j; i++)
            suma += L[j][i] * v[i];
        v[j] = A[j][j] - suma;
        D[j][j] = v[j];

        for(int i=j+1; i<n; i++) {
            suma = 0;
            for(int k=0; k<j; k++)
                suma += L[i][k] * v[k];
            L[i][j] = (A[i][j] - suma) / v[j];
        }
    }
    for(int i=0; i<n; i++)
        L[i][i] = 1.0;

    free(v);
}


//VECTORES Y VALORES PROPIOS

// Metodo de la Potencia
double *metodoPotencia(int k_val, int n, double **A, double **eigenvectores, double TOL, int MAX_ITER) {
    double *eigenvalores = genVector_double(k_val);

    for(int k=0; k<k_val; k++) {
        //Inicializa vector v0
        double *v0 = genVector_double(n);
        for(int i=0; i<n; i++)
            v0[i] = 1 / sqrt(n);
        
        int iter = 1;
        double lambda = 0.0, lambda_new;
        double *v1, valor = 10 * 10;

        while( iter <= MAX_ITER && valor > TOL) {
            v1 = matrizXvector(n, A, v0);

            double num = productoPunto(n, v1, v1);
            double den = productoPunto(n, v1, v0);
            lambda_new = num / den;

            valor = fabs(lambda - lambda_new);
            lambda = lambda_new;

            for(int i=0; i<n; i++)
                v0[i] = v1[i] / normaVector(n,v1);

            free(v1);
            iter++;
        }

        eigenvalores[k] = lambda;
        
        for(int i=0; i<n; i++)
            eigenvectores[k][i] = v0[i];

        for(int i=0; i<n; i++) {
            for(int j=0; j<n; j++) {
                A[i][j] -= lambda * v0[i] * v0[j];
            }
        }

        free(v0);
    }

    return eigenvalores;
}


// Metodo de la Potencia Inversa
double *metodoPotenciaInversa(int k_val, int n, double **A, double **eigenvectores, double TOL, int MAX_ITER) {
    double *eigenvalores = genVector_double(k_val);
    for(int k=0; k<k_val; k++) {
        //Factoriza A
        double **L = genMatriz_double(n,n);
        double **U = genMatriz_double(n,n);
        Crout(n, A, L, U);

        //Inicializa vector v0
        double *v0 = genVector_double(n);
        for(int i=0; i<n; i++)
            v0[i] = 1 / sqrt(n);
        
        int iter = 1;
        double lambda = 0.0, lambda_old = 0.0, coef;
        double *v1, valor = 10 * 10;

        while( iter <= MAX_ITER && valor > TOL) {
            for(int i=0; i<k_val; i++) {
                coef = productoPunto(n, v0, eigenvectores[i]);
                for(int h=0; h<n; h++) {
                    v0[h] -= coef * eigenvectores[i][h];
                }
            }

            v1 = resuelveCrout(n, L, U, v0);

            double num = productoPunto(n, v1, v0);
            double den = productoPunto(n, v1, v1);
            lambda = num / den;

            valor = fabs(lambda - lambda_old);
            lambda_old = lambda;

            for(int i=0; i<n; i++)
                v0[i] = v1[i] / normaVector(n,v1);

            free(v1);
            iter++;
        }

        eigenvalores[k] = lambda;
        
        for(int i=0; i<n; i++)
            eigenvectores[k][i] = v0[i];

        for(int i=0; i<n; i++) {
            free(L[i]);
            free(U[i]);
        }
        free(L);
        free(U);
        free(v0);
    }

    return eigenvalores;
}


// Metodo Jacobi
void eigenJacobi(int n, double **A, double *eigenvalues, double **eigenvectors, double TOL, int MAX_ITER) {
    int iter = 1;
    double x, y, z, c, s, maximo, suma, **Phi, **temp;
    int k, l;

    while( iter < MAX_ITER) {
        k = 0;
        l = 1;
        maximo = fabs(A[k][l]);
        for(int i=0; i<n-1; i++){
            for(int j=i+1; j<n; j++){
                if(fabs(A[i][j]) > maximo){
                    k = i;
                    l = j;
                    maximo = fabs(A[i][j]);
                }
            }
        }

        if( maximo < TOL )
            break;
    
        y = A[k][k] - A[l][l];
        if( fabs(y) < 1e-8 ) {
            c = s = 1 / sqrt(2);
        }
        else {
            x = 2 * A[k][l];
            z = sqrt(x*x + y*y);
            c = sqrt((z + y) / (2 * z));
            s = sqrt((z - y) / (2 * z));
            s = (x / y < 0) ? s : -s;
        }

        Phi = matrizIdentidad(n);
        Phi[k][k] = c;
        Phi[l][l] = c;
        Phi[k][l] = s;
        Phi[l][k] = -s;

        double **PT = transpuestaMatriz(Phi, n, n);
        double **PA = productoMatriz(A, PT, n);
        double **a = productoMatriz(Phi, PA, n);

        for(int i=0; i<n; i++) {
            for(int j=0; j<n; j++) {
                A[i][j] = a[i][j];
            }
        }

        temp = productoMatriz(eigenvectors, PT, n);
        for(int i=0; i<n; i++) {
            for(int j=0; j<n; j++) {
                eigenvectors[i][j] = temp[i][j];
            }
        }

        for(int i=0; i<n; i++)  {
            free(PT[i]);
            free(PA[i]);
            free(a[i]);
            free(temp[i]);
            free(Phi[i]);
        }
        free(Phi);
        free(PT);
        free(PA);
        free(a);
        free(temp);
        iter++;
    }

    if( iter == MAX_ITER ) {
        printf("No se pudieron calcular los valores propios.\n");
        return;
    }

    for(int i=0; i<n; i++)
        eigenvalues[i] = A[i][i];

}


//ECUACIÓN DE CALOR

double *Ec_Calor(double Q, double K, double phi_0, double phi_n, double l, int n) {
    double **A = genMatriz_double(n-1, n-1);
    double *b = genVector_double(n-1);
    double delta_x = l / n;

    //Inicializamos la matriz del sistema
    A[0][0] = 2; A[0][1] = -1; //Primera fila
    for(int i=1; i<n-2; i++) {
        A[i][i] = 2;
        A[i][i+1] = -1;
        A[i][i-1] = -1;
    }
    A[n-2][n-2] = 2; A[n-2][n-3] = -1; //Ultima fila

    //Inicializamos el vector del sistema
    b[0] = phi_0 + ((Q * delta_x * delta_x) / K);
    for(int i=1; i<n-1; i++)
        b[i] = (Q * delta_x * delta_x) / K;
    b[n-2] = phi_n + ((Q * delta_x * delta_x) / K);

    //Factorizamos la matriz en LL^T con Cholesky
    double **L = Cholesky_LLT(n-1, A);

    //Resolvemos Ly = b
    double *y = triangularInferior(n-1, L, b);

    //Resolvemos LTx = y
    double **LT = transpuestaMatriz(L, n-1, n-1);
    double *x = triangularSuperior(n-1, LT, y);

    for(int i = 0; i < n-1; i++) {
        free(L[i]);
        free(LT[i]);
        free(A[i]);
    }
    free(A);
    free(L); 
    free(LT);
    free(b);
    free(y);

    return x; 
}