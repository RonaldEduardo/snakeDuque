#ifndef TYPES_H
#define TYPES_H

// Substituindo stdbool.h por constantes
#define TRUE 1
#define FALSE 0

// Coordenada e publica pois eh um dado de troca simples (Value Object)
typedef struct
{
    int x;
    int y;
} Coordinate;

#endif