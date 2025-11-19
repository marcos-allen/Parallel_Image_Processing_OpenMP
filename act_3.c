#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <time.h>
#include <omp.h>
#include <math.h>
#include "funciones_img.h"
#define NUM_THREADS 30

void efectos_img(char id[], char path[]);

int main() {
    omp_set_num_threads(NUM_THREADS);
    double inicio, final;
    inicio = omp_get_wtime();

    #pragma omp parallel
{
        #pragma omp sections
        {
            #pragma omp section
                efectos_img("1","./img/image01.bmp");
            #pragma omp section
                efectos_img("2","./img/image02.bmp");
            #pragma omp section
                efectos_img("3","./img/image03.bmp");
            #pragma omp section
                efectos_img("4","./img/image04.bmp");
            #pragma omp section
                efectos_img("5","./img/image05.bmp");
            #pragma omp section
                efectos_img("6","./img/image06.bmp");
            #pragma omp section
                efectos_img("7","./img/image07.bmp");
            #pragma omp section
                efectos_img("8","./img/image08.bmp");
            #pragma omp section
                efectos_img("9","./img/image09.bmp");
            #pragma omp section
                efectos_img("10","./img/image10.bmp");
            #pragma omp section
                efectos_img("11","./img/image11.bmp");
            #pragma omp section
                efectos_img("12","./img/image12.bmp");
            #pragma omp section
                efectos_img("13","./img/image13.bmp");
            #pragma omp section
                efectos_img("14","./img/image14.bmp");
            #pragma omp section
                efectos_img("15","./img/image15.bmp");
            #pragma omp section
                efectos_img("16","./img/image16.bmp");
            #pragma omp section
                efectos_img("17","./img/image17.bmp");
            #pragma omp section
                efectos_img("18","./img/image18.bmp");
            #pragma omp section
                efectos_img("19","./img/image19.bmp");
            #pragma omp section
                efectos_img("20","./img/image20.bmp");
            #pragma omp section
                efectos_img("21","./img/image21.bmp");
            #pragma omp section
                efectos_img("22","./img/image22.bmp");
            #pragma omp section
                efectos_img("23","./img/image23.bmp");
            #pragma omp section
                efectos_img("24","./img/image24.bmp");
            #pragma omp section
                efectos_img("25","./img/image25.bmp");
            #pragma omp section
                efectos_img("26","./img/image26.bmp");
            #pragma omp section
                efectos_img("27","./img/image27.bmp");
            #pragma omp section
                efectos_img("28","./img/image28.bmp");
            #pragma omp section
                efectos_img("29","./img/image29.bmp");
            #pragma omp section
                efectos_img("30","./img/image30.bmp");
        }
}
    final = omp_get_wtime();
    printf("Tiempo total: %lf s\n", final - inicio);
    return (0);
}

void efectos_img(char id[], char path[]) {
    double t1, t2;
    char mask[80];
    
    t1 = omp_get_wtime();
    snprintf(mask, sizeof(mask), "%sBlur", id);
    blur(57, mask, path);
    t2 = omp_get_wtime();
    printf("Blur %s: %lf s\n", id, t2-t1);
    
    t1 = omp_get_wtime();
    snprintf(mask, sizeof(mask), "%sBW", id);
    escala_gris(mask, path);
    t2 = omp_get_wtime();
    printf("Grayscale %s: %lf s\n", id, t2-t1);
    
    t1 = omp_get_wtime();
    snprintf(mask, sizeof(mask), "%shor_im", id);
    inv_horizontal(mask, path);
    t2 = omp_get_wtime();
    printf("Horizontal %s: %lf s\n", id, t2-t1);
    
    t1 = omp_get_wtime();
    snprintf(mask, sizeof(mask), "%sver_im", id);
    inv_vertical(mask, path);
    t2 = omp_get_wtime();
    printf("Vertical %s: %lf s\n", id, t2-t1);
}