#include <stdio.h>

#ifdef _WIN32
#include <windows.h>
#else
#include <time.h>
#endif

// Function to calculate the n-th Fibonacci number iteratively
unsigned long long int fibonacci(unsigned int n) {
    unsigned long long int  a = 0, b = 1, temp;

    // If n is 0 or 1, the Fibonacci number is n itself
    if (n == 0) {
        return 0;
    }
    if (n == 1) {
        return 1;
    }

    // Calculate Fibonacci numbers iteratively from 2 to n
    for (unsigned int i = 2; i <= n; ++i) {
        temp = a + b;
        a = b;
        b = temp;
    }

    return b;
}

int main() {
    unsigned int n; 
    unsigned long long result;


    #ifdef _WIN32
      LARGE_INTEGER frequency;
      LARGE_INTEGER start;
      LARGE_INTEGER end;
      double interval;

      QueryPerformanceFrequency(&frequency);
      QueryPerformanceCounter(&start);
    #else
      struct timespec start, end;
      double interval;

      clock_gettime(CLOCK_REALTIME, &start);
    #endif

    // Input: Get the value of n from the user
    printf("Enter the value of n: ");
    scanf("%u", &n);

    result = fibonacci(n);
    

    #ifdef _WIN32
      QueryPerformanceCounter(&end);
      interval = (double)(end.QuadPart - start.QuadPart) / frequency.QuadPart;
      printf("Elapsed time (Windows) = %f seconds\n", interval);
    #else
      clock_gettime(CLOCK_REALTIME, &end);
      interval = (end.tv_sec - start.tv_sec) + (end.tv_nsec - start.tv_nsec) / 1e9;
      printf("Elapsed time (Linux) = %f seconds\n", interval);
    #endif

    // Output: Print the n-th Fibonacci number
    printf("The %u-th Fibonacci number is: %llu\n", n, result);

    return 0;
}
