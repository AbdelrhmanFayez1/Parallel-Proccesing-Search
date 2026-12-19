#include <stdio.h>
#include <omp.h>

int main() {

    int arr[] = {
        10, 20, 30, 40,
        50, 60, 70, 80,
        90, 100, 110, 120,
        130, 140, 150, 160
    };

    int n = 16;
    int target = 60;
    int found_index = -1;

    double start, end;

    start = omp_get_wtime();

    #pragma omp parallel for num_threads(4)
    for (int i = 0; i < n; i++) {

        if (arr[i] == target) {

            #pragma omp critical
            {
                if (found_index == -1) {
                    found_index = i;
                }
            }

        }
    }

    end = omp_get_wtime();

    if (found_index != -1) {
        printf("Target found!\n");
        printf("Target: %d\n", target);
        printf("Index: %d\n", found_index);
    }
    else {
        printf("Target not found!\n");
    }

    printf("Execution Time: %f seconds\n", end - start);

    return 0;
}