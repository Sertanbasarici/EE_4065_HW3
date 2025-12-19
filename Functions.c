#include <stdint.h>
#include <stddef.h>

// Question 1
uint8_t otsu_threshold_u8(const uint8_t *img, uint32_t nPixels)
{
    uint32_t hist[256];
    for (int i = 0; i < 256; i++) hist[i] = 0;

    for (uint32_t i = 0; i < nPixels; i++) hist[img[i]]++;

    uint64_t sumAll = 0;
    for (int i = 0; i < 256; i++) sumAll += (uint64_t)i * (uint64_t)hist[i];

    uint64_t sumB = 0;
    uint32_t wB = 0;
    uint32_t total = nPixels;

    double maxVar = -1.0;
    uint8_t bestT = 0;

    for (int t = 0; t < 256; t++) {
        wB += hist[t];
        if (wB == 0) continue;

        uint32_t wF = total - wB;
        if (wF == 0) break;

        sumB += (uint64_t)t * (uint64_t)hist[t];

        double mB = (double)sumB / (double)wB;
        double mF = (double)(sumAll - sumB) / (double)wF;

        double diff = mB - mF;
        double varBetween = (double)wB * (double)wF * diff * diff;

        if (varBetween > maxVar) {
            maxVar = varBetween;
            bestT = (uint8_t)t;
        }
    }

    return bestT;
}

void apply_threshold_u8(const uint8_t *in, uint8_t *out, uint32_t nPixels, uint8_t T)
{
    for (uint32_t i = 0; i < nPixels; i++)
        out[i] = (in[i] > T) ? 255 : 0;
}

// Question 2
uint8_t otsu_threshold_u8(const uint8_t *img, uint32_t nPixels)
{
    uint32_t hist[256] = {0};

    for (uint32_t i = 0; i < nPixels; i++)
        hist[img[i]]++;

    uint64_t sumAll = 0;
    for (int i = 0; i < 256; i++)
        sumAll += (uint64_t)i * hist[i];

    uint64_t sumB = 0;
    uint32_t wB = 0;
    double maxVar = -1.0;
    uint8_t T = 0;

    for (int t = 0; t < 256; t++) {
        wB += hist[t];
        if (wB == 0) continue;

        uint32_t wF = nPixels - wB;
        if (wF == 0) break;

        sumB += (uint64_t)t * hist[t];

        double mB = (double)sumB / wB;
        double mF = (double)(sumAll - sumB) / wF;

        double varBetween = (double)wB * wF * (mB - mF) * (mB - mF);
        if (varBetween > maxVar) {
            maxVar = varBetween;
            T = (uint8_t)t;
        }
    }
    return T;
}

void rgb_to_gray_u8(const uint8_t *rgb, uint8_t *gray, uint32_t nPixels)
{
    for (uint32_t i = 0; i < nPixels; i++) {
        uint8_t r = rgb[3*i];
        uint8_t g = rgb[3*i + 1];
        uint8_t b = rgb[3*i + 2];

        gray[i] = (uint8_t)((77*r + 150*g + 29*b) >> 8);
    }
}

void color_otsu_binary_u8(const uint8_t *rgb, uint8_t *bin, uint32_t nPixels)
{
    static uint8_t gray[320*240];

    rgb_to_gray_u8(rgb, gray, nPixels);

    uint8_t T = otsu_threshold_u8(gray, nPixels);

    for (uint32_t i = 0; i < nPixels; i++)
        bin[i] = (gray[i] > T) ? 255 : 0;
}

// Question 3 
typedef struct {
    uint16_t w;
    uint16_t h;
    const uint8_t *in;
    uint8_t *out;
} ImgU8;

static inline uint32_t idx(uint16_t x, uint16_t y, uint16_t w) {
    return (uint32_t)y * (uint32_t)w + (uint32_t)x;
}

void morph_dilate3x3_u8(const uint8_t *in, uint8_t *out, uint16_t w, uint16_t h)
{
    for (uint16_t y = 0; y < h; y++) {
        for (uint16_t x = 0; x < w; x++) {
            uint8_t v = 0;

            for (int8_t ky = -1; ky <= 1 && v == 0; ky++) {
                int16_t yy = (int16_t)y + ky;
                if (yy < 0 || yy >= (int16_t)h) continue;

                for (int8_t kx = -1; kx <= 1; kx++) {
                    int16_t xx = (int16_t)x + kx;
                    if (xx < 0 || xx >= (int16_t)w) continue;

                    if (in[idx((uint16_t)xx, (uint16_t)yy, w)] != 0) {
                        v = 255;
                        break;
                    }
                }
            }
            out[idx(x, y, w)] = v;
        }
    }
}

void morph_erode3x3_u8(const uint8_t *in, uint8_t *out, uint16_t w, uint16_t h)
{
    for (uint16_t y = 0; y < h; y++) {
        for (uint16_t x = 0; x < w; x++) {
            uint8_t v = 255;

            for (int8_t ky = -1; ky <= 1 && v == 255; ky++) {
                int16_t yy = (int16_t)y + ky;
                if (yy < 0 || yy >= (int16_t)h) { v = 0; break; }

                for (int8_t kx = -1; kx <= 1; kx++) {
                    int16_t xx = (int16_t)x + kx;
                    if (xx < 0 || xx >= (int16_t)w) { v = 0; break; }

                    if (in[idx((uint16_t)xx, (uint16_t)yy, w)] == 0) {
                        v = 0;
                        break;
                    }
                }
            }
            out[idx(x, y, w)] = v;
        }
    }
}

void morph_open3x3_u8(const uint8_t *in, uint8_t *tmp, uint8_t *out, uint16_t w, uint16_t h)
{
    morph_erode3x3_u8(in, tmp, w, h);
    morph_dilate3x3_u8(tmp, out, w, h);
}

void morph_close3x3_u8(const uint8_t *in, uint8_t *tmp, uint8_t *out, uint16_t w, uint16_t h)
{
    morph_dilate3x3_u8(in, tmp, w, h);
    morph_erode3x3_u8(tmp, out, w, h);
}