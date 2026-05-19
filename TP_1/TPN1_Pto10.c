#include <stdio.h>

int main() {
    int binario, decimal = 0, resto, base = 1;

    printf("Ingrese un numero en binario: ");
    scanf("%d", &binario);

    while(binario > 0) {
        resto = binario % 10;       // Agarro el ultimo digito
        decimal += resto * base;    // Sumo el resultado
        binario /= 10;              // Elimino el ultimo digito
        base *= 2;                  // Aumento la base (2^n)
    }

    printf("El numero en decimal es: %d\n", decimal);
        
    return 0;
}
