#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <stdint.h>
#include "wav_io.h"
#include "dct.h"

#define BLOCK_SIZE 1024
#define Q_STEP 10  // Quantization step size

int16_t clamp_sample(float value) {
    if (value > 32767) return 32767;
    if (value < -32768) return -32768;
    return (int16_t)value;
}

int main() {
    const char* input_file = "input.wav";
    const char* output_file = "output.wav";

    // Load WAV file
    WAV wav = read_wav(input_file);
    if (!wav.data) {
        fprintf(stderr, "Error reading WAV file.\n");
        return 1;
    }

    printf("Loaded WAV: %d samples, %d Hz, %d channels\n", wav.num_samples, wav.sample_rate, wav.num_channels);

    // Allocate memory for processed data
    float* dct_block = malloc(sizeof(float) * BLOCK_SIZE);
    float* idct_block = malloc(sizeof(float) * BLOCK_SIZE);
    int16_t* processed_data = malloc(sizeof(int16_t) * wav.num_samples);

    if (!dct_block || !idct_block || !processed_data) {
        fprintf(stderr, "Memory allocation failed.\n");
        return 1;
    }

    // Process in blocks
    for (int i = 0; i < wav.num_samples; i += BLOCK_SIZE) {
        int block_len = (i + BLOCK_SIZE > wav.num_samples) ? (wav.num_samples - i) : BLOCK_SIZE;

        // Load block and convert to float
        for (int j = 0; j < block_len; j++) {
            dct_block[j] = (float)wav.data[i + j];
        }

        // Apply DCT
        dct(dct_block, block_len);

        // Quantization
        for (int j = 0; j < block_len; j++) {
            dct_block[j] = roundf(dct_block[j] / Q_STEP);
        }

        // Dequantization
        for (int j = 0; j < block_len; j++) {
            dct_block[j] = dct_block[j] * Q_STEP;
        }

        // Inverse DCT
        idct(dct_block, idct_block, block_len);

        // Convert back to int16_t and store
        for (int j = 0; j < block_len; j++) {
            processed_data[i + j] = clamp_sample(idct_block[j]);
        }
    }

    // Save processed data to new WAV
    write_wav(output_file, &wav, processed_data);

    printf("Processed audio written to: %s\n", output_file);

    // Clean up
    free(wav.data);
    free(dct_block);
    free(idct_block);
    free(processed_data);

    return 0;
}
