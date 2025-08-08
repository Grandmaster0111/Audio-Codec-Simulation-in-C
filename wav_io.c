#include "wav_io.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    char chunkID[4];
    uint32_t chunkSize;
    char format[4];
    char subchunk1ID[4];
    uint32_t subchunk1Size;
    uint16_t audioFormat;
    uint16_t numChannels;
    uint32_t sampleRate;
    uint32_t byteRate;
    uint16_t blockAlign;
    uint16_t bitsPerSample;
    char subchunk2ID[4];
    uint32_t subchunk2Size;
} WAVHeader;

WAV read_wav(const char* filename) {
    FILE* file = fopen(filename, "rb");
    WAV wav = {0};

    if (!file) {
        fprintf(stderr, "Cannot open file %s\n", filename);
        return wav;
    }

    WAVHeader header;
    fread(&header, sizeof(WAVHeader), 1, file);

    if (strncmp(header.chunkID, "RIFF", 4) != 0 || strncmp(header.format, "WAVE", 4) != 0) {
        fprintf(stderr, "Invalid WAV file.\n");
        fclose(file);
        return wav;
    }

    wav.sample_rate = header.sampleRate;
    wav.num_channels = header.numChannels;
    int num_samples = header.subchunk2Size / (header.bitsPerSample / 8);
    wav.num_samples = num_samples;

    wav.data = (int16_t*)malloc(sizeof(int16_t) * num_samples);
    fread(wav.data, sizeof(int16_t), num_samples, file);

    fclose(file);
    return wav;
}

void write_wav(const char* filename, WAV* ref_wav, int16_t* data) {
    FILE* file = fopen(filename, "wb");
    if (!file) {
        fprintf(stderr, "Cannot write to file %s\n", filename);
        return;
    }

    int data_size = ref_wav->num_samples * sizeof(int16_t);

    WAVHeader header;
    memcpy(header.chunkID, "RIFF", 4);
    header.chunkSize = 36 + data_size;
    memcpy(header.format, "WAVE", 4);
    memcpy(header.subchunk1ID, "fmt ", 4);
    header.subchunk1Size = 16;
    header.audioFormat = 1;
    header.numChannels = ref_wav->num_channels;
    header.sampleRate = ref_wav->sample_rate;
    header.byteRate = ref_wav->sample_rate * ref_wav->num_channels * sizeof(int16_t);
    header.blockAlign = ref_wav->num_channels * sizeof(int16_t);
    header.bitsPerSample = 16;
    memcpy(header.subchunk2ID, "data", 4);
    header.subchunk2Size = data_size;

    fwrite(&header, sizeof(WAVHeader), 1, file);
    fwrite(data, sizeof(int16_t), ref_wav->num_samples, file);
    fclose(file);
}
