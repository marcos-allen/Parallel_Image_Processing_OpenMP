#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <omp.h>

extern void escala_gris(char mask[20], char path[80])
{
    FILE *image = fopen(path, "rb");
    char add_char[120];
    snprintf(add_char, sizeof(add_char), "./img/%s.bmp", mask);
    printf("%s\n", add_char);
    FILE *outputImage = fopen(add_char, "wb");

    long ancho, alto;
    unsigned char xx[54];
    for(int i=0; i<54; i++) {
      xx[i] = fgetc(image);
      fputc(xx[i], outputImage);
    }
    
    ancho = (long)xx[20]*65536 + (long)xx[19]*256 + (long)xx[18];
    alto = (long)xx[24]*65536 + (long)xx[23]*256 + (long)xx[22];

    int widthWithPadding = (ancho * 3 + 3) & -4;
    long totalPixelSize = alto * widthWithPadding;

    unsigned char *pixelData = (unsigned char *)malloc(totalPixelSize * sizeof(unsigned char));
    
    long j = 0;
    while(j < totalPixelSize && !feof(image)){
        pixelData[j] = fgetc(image);
        j++;
    }
    
    #pragma omp parallel
    {
        #pragma omp for
        for (long y = 0; y < alto; y++)
        {
            for (long x = 0; x < ancho; x++)
            {
                long index = (y * widthWithPadding) + (x * 3);
                
                unsigned char blue  = pixelData[index];
                unsigned char green = pixelData[index + 1];
                unsigned char red   = pixelData[index + 2];
                
                unsigned char pixel = (unsigned char)(0.21 * red + 0.72 * green + 0.07 * blue);
                
                pixelData[index] = pixel;
                pixelData[index + 1] = pixel;
                pixelData[index + 2] = pixel;
            }
        } 
    } 

    for(long i = 0; i < totalPixelSize; i++){
        fputc(pixelData[i], outputImage);
    }

    fclose(image);
    fclose(outputImage);
    free(pixelData);
}

extern void inv_vertical(char mask[20], char path[80])
{
    FILE *image = fopen(path, "rb");
    char add_char[120];
    snprintf(add_char, sizeof(add_char), "./img/%s.bmp", mask);
    printf("%s\n", add_char);
    FILE *outputImage = fopen(add_char, "wb");

    long ancho, alto;
    unsigned char xx[54];
    for(int i=0; i<54; i++) {
      xx[i] = fgetc(image);
      fputc(xx[i], outputImage);
    }
    
    ancho = (long)xx[20]*65536 + (long)xx[19]*256 + (long)xx[18];
    alto = (long)xx[24]*65536 + (long)xx[23]*256 + (long)xx[22];

    int widthWithPadding = (ancho * 3 + 3) & -4;
    long totalPixelSize = alto * widthWithPadding;

    unsigned char *pixelData = (unsigned char *)malloc(totalPixelSize * sizeof(unsigned char));
    
    long j = 0;
    while(j < totalPixelSize && !feof(image)){
        pixelData[j] = fgetc(image);
        j++;
    }
    
    #pragma omp parallel
    {
        
        #pragma omp for
        for (long y = 0; y < alto / 2; y++) {
            
            long index_top_start = y * widthWithPadding;
            long index_bottom_start = (alto - 1 - y) * widthWithPadding;
            
            for (int i = 0; i < widthWithPadding; i++) {
                unsigned char temp = pixelData[index_top_start + i];
                pixelData[index_top_start + i] = pixelData[index_bottom_start + i];
                pixelData[index_bottom_start + i] = temp;
            }
        }    
    }

    for(long i = 0; i < totalPixelSize; i++){
        fputc(pixelData[i], outputImage);
    }

    fclose(image);
    fclose(outputImage);
    free(pixelData);
}

extern void inv_horizontal(char mask[20], char path[80])
{
    FILE *image = fopen(path, "rb");
    char add_char[120];
    snprintf(add_char, sizeof(add_char), "./img/%s.bmp", mask);
    printf("%s\n", add_char);
    FILE *outputImage = fopen(add_char, "wb");

    long ancho, alto;
    unsigned char xx[54];
    for(int i=0; i<54; i++) {
      xx[i] = fgetc(image);
      fputc(xx[i], outputImage);
    }
    
    ancho = (long)xx[20]*65536 + (long)xx[19]*256 + (long)xx[18];
    alto = (long)xx[24]*65536 + (long)xx[23]*256 + (long)xx[22];
    
    int widthWithPadding = (ancho * 3 + 3) & -4;
    long totalPixelSize = alto * widthWithPadding;

    unsigned char *pixelData = (unsigned char *)malloc(totalPixelSize * sizeof(unsigned char));
    
    long j = 0;
    while(j < totalPixelSize && !feof(image)){
        pixelData[j] = fgetc(image);
        j++;
    }

    #pragma omp parallel
    {
        #pragma omp for
        for (long y = 0; y < alto; y++) {

            long row_start_index = y * widthWithPadding;
            
            for (long x = 0; x < ancho / 2; x++) {
                long index_left = row_start_index + (x * 3);
                long index_right = row_start_index + ((ancho - 1 - x) * 3);
                
                unsigned char temp_b = pixelData[index_left];
                pixelData[index_left] = pixelData[index_right];
                pixelData[index_right] = temp_b;

                unsigned char temp_g = pixelData[index_left + 1];
                pixelData[index_left + 1] = pixelData[index_right + 1];
                pixelData[index_right + 1] = temp_g;

                unsigned char temp_r = pixelData[index_left + 2];
                pixelData[index_left + 2] = pixelData[index_right + 2];
                pixelData[index_right + 2] = temp_r;
            }
        }    
    }

    for(long i = 0; i < totalPixelSize; i++){
        fputc(pixelData[i], outputImage);
    }

    fclose(image);
    fclose(outputImage);
    free(pixelData);
}

extern void blur(int mm, char mask[20], char path[80])
{
    FILE *image = fopen(path, "rb");
    char add_char[80] = "./img/";
    char mma[20];
    strcat(add_char, mask);
    sprintf(mma, "%d", mm);
    strcat(add_char, mma);
    strcat(add_char, ".bmp");
    FILE *outputImage = fopen(add_char, "wb");

    long ancho, alto;
    int j;

    unsigned char xx[54];
    for(int i=0; i<54; i++) {
      xx[i] = fgetc(image);
      fputc(xx[i], outputImage);
    }
    ancho = (long)xx[20]*65536+(long)xx[19]*256+(long)xx[18];
    alto = (long)xx[24]*65536+(long)xx[23]*256+(long)xx[22];
    
    int widthWithPadding = (ancho * 3 + 3) & -4;
    long totalSize = (long)widthWithPadding * (long)alto;
    
    unsigned char *pixelData = (unsigned char *)malloc(totalSize);
    unsigned char *output = (unsigned char *)malloc(totalSize);
    
    j = 0;
    while(j < totalSize && !feof(image)){
        pixelData[j] = fgetc(image);
        j++;
    }
    
    int kernelRadius = (mm - 1) / 2;
    
    #pragma omp parallel
    {
        #pragma omp for
        for (int y = 0; y < alto; y++)
        {
            for (int x = 0; x < ancho; x++)
            {
                unsigned int rSum = 0;
                unsigned int gSum = 0;
                unsigned int bSum = 0;
                int pond = 0;

                for (int ky = -kernelRadius; ky <= kernelRadius; ky++)
                {
                    for (int kx = -kernelRadius; kx <= kernelRadius; kx++)
                    {
                        int i = y + ky;
                        int j = x + kx;

                        if (i < 0 || i >= alto || j < 0 || j >= ancho)
                            continue;

                        int index = (i * widthWithPadding) + (j * 3);
                        bSum += pixelData[index];
                        gSum += pixelData[index + 1];
                        rSum += pixelData[index + 2];
                        pond++;
                    }
                }

                unsigned char bAvg = bSum / pond;
                unsigned char gAvg = gSum / pond;
                unsigned char rAvg = rSum / pond;

                int index = (y * widthWithPadding) + (x * 3);
                output[index] = bAvg;
                output[index + 1] = gAvg;
                output[index + 2] = rAvg;
            }
        }
    }
    
    for(long i = 0; i < totalSize; i++){
        fputc(output[i], outputImage);
    }
    
    fclose(image);
    fclose(outputImage);
    free(pixelData);
    free(output);
}