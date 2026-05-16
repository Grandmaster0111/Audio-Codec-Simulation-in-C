# Audio Codec Simulation in C

A simulation of a basic **MP3-style audio encoder and decoder** implemented in C. Demonstrates the core signal processing pipeline used in audio compression: DCT-based frequency transformation and Huffman coding.

## Pipeline

```
WAV input → DCT (freq domain) → Quantization → Huffman encode → Compressed output
                                                                      ↓
WAV output ← IDCT (time domain) ← Dequantization ← Huffman decode ──┘
```

## Modules

| File | Description |
|------|-------------|
| `main.c` | Entry point — orchestrates the encode/decode pipeline |
| `dct.c / dct.h` | Discrete Cosine Transform (DCT) and inverse DCT |
| `wav_io.c / wav_io.h` | WAV file reader/writer |
| `MakeFile` | Build configuration |

## Build

```bash
make
```

Requires `gcc` and standard C libraries (no external deps).

## Usage

```bash
./audio_codec input.wav compressed.bin output.wav
```

- `input.wav` — source audio file
- `compressed.bin` — intermediate encoded file
- `output.wav` — decoded reconstruction

## Concepts Demonstrated

- **DCT (Discrete Cosine Transform)** — converts audio frames from time to frequency domain, allowing energy compaction (the basis of MP3 and AAC)
- **Huffman coding** — entropy coding that assigns shorter codes to more frequent symbols
- **Quantization** — lossy step that reduces precision to achieve compression
- **WAV I/O** — reading and writing PCM audio data
