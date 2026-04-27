#include <stdio.h>
#include <stdlib.h>
#include <omp.h>

double f(double x) {
    return x * x;
}

int main() {
    int n, n_threads;
    printf("Enter no of trapezoids: ");
    if (scanf("%d", &n) != 1 || n <= 0) return 1;
    double a, b;
    printf("Enter a and b: ");
    if (scanf("%lf %lf", &a, &b) != 2) return 1;
    printf("Enter no of threads: ");
    if (scanf("%d", &n_threads) != 1 || n_threads <= 0) return 1;

    double h = (b - a) / n;
    double sum = 0.0;
    int i;


    double *partial_sum = malloc(sizeof(double) * n_threads);
    double *thread_time_ms = malloc(sizeof(double) * n_threads);
    for (int t = 0; t < n_threads; ++t) { partial_sum[t] = 0.0; thread_time_ms[t] = 0.0; }

    double total_start = omp_get_wtime();

    #pragma omp parallel num_threads(n_threads)
    {
        int tid = omp_get_thread_num();
        double t_start = omp_get_wtime();


        double local_sum = 0.0;

        #pragma omp for nowait
        for (i = 1; i < n; i++) {
            double x = a + i * h;
            double fx = f(x);
            local_sum += fx;


            printf("Thread %d processed trapezoid %d, x = %.6f, f(x) = %.6f\n", tid, i, x, fx);
        }


        partial_sum[tid] = local_sum;

        double t_end = omp_get_wtime();
        thread_time_ms[tid] = (t_end - t_start) * 1000.0;


        printf("Thread %d local Area = %.12f, time = %.3f ms\n", tid, local_sum, thread_time_ms[tid]);
    }

    for (int t = 0; t < n_threads; ++t) sum += partial_sum[t];

    double integral = h * ((f(a) + f(b)) / 2.0 + sum);

    double total_end = omp_get_wtime();
    double total_time_ms = (total_end - total_start) * 1000.0;

    printf("Total Area = %.12f\n", integral);
    printf("Total execution time = %.3f ms\n", total_time_ms);

    free(partial_sum);
    free(thread_time_ms);
    return 0;
}