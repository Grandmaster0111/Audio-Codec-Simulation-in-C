#include "dct.h"
#include <math.h>

#define PI 3.14159265358979323846

void dct(float* data, int N) {
    float* result = (float*)malloc(N * sizeof(float));
    if (result == NULL) {
        // Handle allocation failure
        return;
    }
    for (int k = 0; k < N; k++) {
        float sum = 0.0;
        for (int n = 0; n < N; n++) {
            sum += data[n] * cos(PI * (n + 0.5) * k / N);
        }
        result[k] = sum * ((k == 0) ? sqrt(1.0 / N) : sqrt(2.0 / N));
    }

    for (int i = 0; i < N; i++) {
        data[i] = result[i];
    }
    free(result);
}

void idct(float* data, float* output, int N) {
    for (int n = 0; n < N; n++) {
        float sum = 0.0;
        for (int k = 0; k < N; k++) {
            float coeff = (k == 0) ? sqrt(1.0 / N) : sqrt(2.0 / N);
            sum += coeff * data[k] * cos(PI * (n + 0.5) * k / N);
        }
        output[n] = sum;
    }
}
