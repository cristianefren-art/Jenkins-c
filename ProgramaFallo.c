#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* Programa de calculos sencillos con ERRORES INTENCIONADOS
   para ver como falla un build en Jenkins. */

int factorial(int n) {
    int r = 1;                      /* ERROR 3: int se desborda a partir de 13! */
    for (int i = 2; i <= n; i++) r *= i;
    return r;
}

int main(int argc, char **argv) {
    int sin_usar = 0;               /* genera un aviso (warning) al compilar, pero no rompe el build */

    if (argc < 3) {
        fprintf(stderr, "Uso: %s <suma|media|maximo|factorial> <numeros...>\n", argv[0]);
        return 1;
    }

    const char *op = argv[1];
    int n = argc - 2;
    int sum = 0;
    for (int i = 0; i < n; i++) sum += atoi(argv[i + 2]);

    if (strcmp(op, "suma") == 0) {
        printf("Suma: %d\n", sum);
    } else if (strcmp(op, "media") == 0) {
        printf("Media: %.2f\n", (double)(sum / n));     /* ERROR 1: division entera, pierde los decimales */
    } else if (strcmp(op, "maximo") == 0) {
        int max = 0;                                     /* ERROR 2: con todos los numeros negativos devuelve 0 */
        for (int i = 0; i < n; i++) {
            int v = atoi(argv[i + 2]);
            if (v > max) max = v;
        }
        printf("Maximo: %d\n", max);
    } else if (strcmp(op, "factorial") == 0) {
        printf("Factorial: %d\n", factorial(atoi(argv[2])));
    } else {
        fprintf(stderr, "Operacion desconocida: %s\n", op);
        return 1;
    }
    return 0;
}
