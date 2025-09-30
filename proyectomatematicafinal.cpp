#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
int hexadecimalADecimal(char hexadecimal[]);
void hexadecimalABinario(char hexadecimal[], char binario[]);
int binarioADecimal(char binario[]);
void decimalABinario(int decimal, char binario[]);
void decimalAOctal(int decimal, char octal[]);
void decimalAHexadecimal(int decimal, char hexadecimal[]);

int hexadecimalADecimal(char hexadecimal[]) {
    int decimal = 0;
    int longitud = strlen(hexadecimal);
    for (int i = 0; i < longitud; i++) {
        char c = hexadecimal[i];
        int valor;
        if (c >= '0' && c <= '9')
            valor = c - '0';
        else if (c >= 'A' && c <= 'F')
            valor = c - 'A' + 10;
        else if (c >= 'a' && c <= 'f')
            valor = c - 'a' + 10;
        else {
            printf("Carácter hexadecimal inválido: %c\n", c);
            return -1;
        }
        decimal = decimal * 16 + valor;
    }
    return decimal;
}
void hexadecimalABinario(char hexadecimal[], char binario[]) {
    int decimal = hexadecimalADecimal(hexadecimal);
    if (decimal == -1) {
        strcpy(binario, "Error");
        return;
    }
    decimalABinario(decimal, binario);
}
// Función para convertir binario a decimal
int binarioADecimal(char binario[]) {
    int decimal = 0;
    int longitud = strlen(binario);
    for (int i = 0; i < longitud; i++) {
        if (binario[i] == '1') {
            decimal += pow(2, longitud - 1 - i);
        }
    }
    return decimal;
}
// Función para convertir decimal a binario
void decimalABinario(int decimal, char binario[]) {
    int i = 0;
    if (decimal == 0) {
        strcpy(binario, "0");
        return;
    }
    while (decimal > 0) {
        binario[i++] = (decimal % 2) + '0';
        decimal /= 2;
    }
    binario[i] = '\0';

    // Invertir resultado
    for (int j = 0; j < i / 2; j++) {
        char temp = binario[j];
        binario[j] = binario[i - 1 - j];
        binario[i - 1 - j] = temp;
    }
}
// Función para convertir decimal a octal
void decimalAOctal(int decimal, char octal[]) {
    int i = 0;
    if (decimal == 0) {
        strcpy(octal, "0");
        return;
    }
    while (decimal > 0) {
        octal[i++] = (decimal % 8) + '0';
        decimal /= 8;
    }
    octal[i] = '\0';

    // Invertir resultado
    for (int j = 0; j < i / 2; j++) {
        char temp = octal[j];
        octal[j] = octal[i - 1 - j];
        octal[i - 1 - j] = temp;
    }
}
// Función para convertir decimal a hexadecimal
void decimalAHexadecimal(int decimal, char hexadecimal[]) {
    int i = 0;
    if (decimal == 0) {
        strcpy(hexadecimal, "0");
        return;
    }
    while (decimal > 0) {
        int resto = decimal % 16;
        if (resto < 10)
            hexadecimal[i++] = resto + '0';
        else
            hexadecimal[i++] = resto - 10 + 'A';
        decimal /= 16;
    }
    hexadecimal[i] = '\0';

    // Invertir resultado
    for (int j = 0; j < i / 2; j++) {
        char temp = hexadecimal[j];
        hexadecimal[j] = hexadecimal[i - 1 - j];
        hexadecimal[i - 1 - j] = temp;
    }
}
int main() {
    int opcion;
    char binario[100];
    char hexadecimal[100];
    int decimal;
    char resultado[100];
    do {
        printf("\n===============================\n");
        printf(" Conversor de Bases Numericas\n");
        printf("===============================\n");
        printf("1. Binario a Hexadecimal\n");
        printf("2. Decimal a Binario\n");
        printf("3. Decimal a Octal\n");
        printf("4. Hexadecimal a Binario\n");
        printf("5. Hexadecimal a Decimal\n");
        printf("6. Salir\n");
        printf("Seleccione una opción (1-6): ");
        scanf("%d", &opcion);

        switch (opcion) {
            case 1:
                printf("Ingrese un número binario: ");
                scanf("%s", binario);
                decimal = binarioADecimal(binario);
                decimalAHexadecimal(decimal, resultado);
                printf("Hexadecimal: %s\n", resultado);
                break;
            case 2:
                printf("Ingrese un número decimal: ");
                scanf("%d", &decimal);
                decimalABinario(decimal, resultado);
                printf("Binario: %s\n", resultado);
                break;
            case 3:
                printf("Ingrese un número decimal: ");
                scanf("%d", &decimal);
                decimalAOctal(decimal, resultado);
                printf("Octal: %s\n", resultado);
                break;
            case 4:
                printf("Ingrese un número hexadecimal: ");
                scanf("%s", hexadecimal);
                hexadecimalABinario(hexadecimal, resultado);
                printf("Binario: %s\n", resultado);
                break;
            case 5:
                printf("Ingrese un número hexadecimal: ");
                scanf("%s", hexadecimal);
                decimal = hexadecimalADecimal(hexadecimal);
                if (decimal != -1)
                    printf("Decimal: %d\n", decimal);
                break;
            case 6:
                printf("Saliendo del programa...\n");
                break;
            default:
                printf("Opción inválida. Intente de nuevo.\n");
        }

    } while (opcion != 6);
    return 0;
}