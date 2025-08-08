#ifndef WAV_IO_H
#define WAV_IO_H

#include <stdint.h>

typedef struct {
    int sample_rate;
    int num_channels;
    int num_samples;
    int16_t* data;
} WAV;

WAV read_wav(const char* filename);
void write_wav(const char* filename, WAV* ref_wav, int16_t* data);

#endif
