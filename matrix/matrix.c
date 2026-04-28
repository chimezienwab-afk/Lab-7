#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

#define MAX 20
#define NUM_THREADS 10

// Global matrices shared across threads
int matA[MAX][MAX];
int matB[MAX][MAX];
int matAdd[MAX][MAX];
int matSub[MAX][MAX];
int matDot[MAX][MAX];

// Structure to pass arguments to our threads
typedef struct {
    int start_row;
    int end_row;
} ThreadArgs;

// ---------------------------------------------------------
// Helper Function: Print Matrix
// ---------------------------------------------------------
void print_matrix(int matrix[MAX][MAX], const char* title) {
    printf("\n--- %s ---\n", title);
    for (int i = 0; i < MAX; i++) {
        for (int j = 0; j < MAX; j++) {
            printf("%5d ", matrix[i][j]);
        }
        printf("\n");
    }
}

// ---------------------------------------------------------
// Thread Function: Matrix Addition
// ---------------------------------------------------------
void* add_matrices(void* arg) {
    ThreadArgs* args = (ThreadArgs*)arg;
    
    for (int i = args->start_row; i < args->end_row; i++) {
        for (int j = 0; j < MAX; j++) {
            matAdd[i][j] = matA[i][j] + matB[i][j];
        }
    }
    pthread_exit(NULL);
}

// ---------------------------------------------------------
// Thread Function: Matrix Subtraction
// ---------------------------------------------------------
void* sub_matrices(void* arg) {
    ThreadArgs* args = (ThreadArgs*)arg;
    
    for (int i = args->start_row; i < args->end_row; i++) {
        for (int j = 0; j < MAX; j++) {
            matSub[i][j] = matA[i][j] - matB[i][j];
        }
    }
    pthread_exit(NULL);
}

// ---------------------------------------------------------
// Thread Function: Matrix Dot Product (Multiplication)
// ---------------------------------------------------------
void* dot_product_matrices(void* arg) {
    ThreadArgs* args = (ThreadArgs*)arg;
    
    for (int i = args->start_row; i < args->end_row; i++) {
        for (int j = 0; j < MAX; j++) {
            matDot[i][j] = 0;
            for (int k = 0; k < MAX; k++) {
                matDot[i][j] += matA[i][k] * matB[k][j];
            }
        }
    }
    pthread_exit(NULL);
}

// ---------------------------------------------------------
// Main Function / Test Runner
// ---------------------------------------------------------
int main() {
    pthread_t threads[NUM_THREADS];
    ThreadArgs thread_args[NUM_THREADS];
    
    // 1. Initialize the matrices with dummy data
    for (int i = 0; i < MAX; i++) {
        for (int j = 0; j < MAX; j++) {
            matA[i][j] = rand() % 10; 
            matB[i][j] = rand() % 10;
        }
    }

    // Print initial matrices as requested by the rubric
    print_matrix(matA, "Matrix A (Initial)");
    print_matrix(matB, "Matrix B (Initial)");

    // Calculate rows per thread robustly
    int rows_per_thread = MAX / NUM_THREADS;

    // 2. Perform Parallel Addition
    for (int i = 0; i < NUM_THREADS; i++) {
        thread_args[i].start_row = i * rows_per_thread;
        // The last thread handles any remainder rows if MAX isn't perfectly divisible
        thread_args[i].end_row = (i == NUM_THREADS - 1) ? MAX : (i + 1) * rows_per_thread;
        
        pthread_create(&threads[i], NULL, add_matrices, (void*)&thread_args[i]);
    }
    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    // 3. Perform Parallel Subtraction
    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_create(&threads[i], NULL, sub_matrices, (void*)&thread_args[i]);
    }
    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    // 4. Perform Parallel Dot Product
    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_create(&threads[i], NULL, dot_product_matrices, (void*)&thread_args[i]);
    }
    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    // 5. Print the resulting matrices as requested by the rubric
    print_matrix(matAdd, "Result: Matrix Addition (A + B)");
    print_matrix(matSub, "Result: Matrix Subtraction (A - B)");
    print_matrix(matDot, "Result: Matrix Dot Product (A * B)");

    printf("\nParallel Matrix Add, Subtract, and Dot Product completed successfully.\n");
    
    return 0;
}