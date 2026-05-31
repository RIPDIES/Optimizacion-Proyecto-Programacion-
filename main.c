#include <stdio.h>

#define MAX_PROD 5
#define MAX_CHARS 30
int compararTextos(char texto1[], char texto2[]) {
    int i = 0;
    while (texto1[i] != '\0' || texto2[i] != '\0') {
        if (texto1[i] != texto2[i]) {
            return 0;
        }
        i++;
    }
    return 1;
}
void copiarTexto(char destino[], char origen[]) {
    int i = 0;
    while (origen[i] != '\0') {
        destino[i] = origen[i];
        i++;
    }
    destino[i] = '\0'; 
}

int main() {
    char nombres[MAX_PROD][MAX_CHARS];
    int cantidades[MAX_PROD];
    float tiempos[MAX_PROD];
    float recursos[MAX_PROD];
    int estado_registro[MAX_PROD] = {0, 0, 0, 0, 0}; 
    float limite_tiempo = 0;
    float limite_recursos = 0;
    int opcion;
    char nombre_buscar[MAX_CHARS];
    int encontrado, indice_encontrado;

    printf("=== BIENVENIDO AL SISTEMA DE OPTIMIZACIÓN DE PLANTA ===\n");
    printf("Antes de empezar, configuremos las capacidades de la fábrica:\n");
    printf("Ingrese el tiempo máximo disponible de la planta (horas): ");
    scanf("%f", &limite_tiempo);
    printf("Ingrese la cantidad máxima de recursos (materia prima): ");
    scanf("%f", &limite_recursos);

    do {
        printf("\n--- MENÚ PRINCIPAL DEL SISTEMA ---\n");
        printf("1. Registrar lote de 5 productos\n");
        printf("2. Buscar y Editar un producto\n");
        printf("3. Buscar y Eliminar un producto\n");
        printf("4. Calcular factibilidad de producción\n");
        printf("5. Salir\n");
        printf("Seleccione una opción: ");
        scanf("%d", &opcion);
        while (getchar() != '\n'); 

        switch (opcion) {
            case 1:
                printf("\n--- REGISTRO DE ELEMENTOS ---\n");
                for (int i = 0; i < MAX_PROD; i++) {
                    printf("\nProducto #%d:\n", i + 1);
                    printf("Nombre: ");
                    scanf("%29[^\n]", nombres[i]); 
                    while (getchar() != '\n');
                    
                    printf("Cantidad demandada: ");
                    scanf("%d", &cantidades[i]);
                    
                    printf("Tiempo de fabricación unitario (horas): ");
                    scanf("%f", &tiempos[i]);
                    
                    printf("Recursos necesarios por unidad: ");
                    scanf("%f", &recursos[i]);
                    while (getchar() != '\n');
                    
                    estado_registro[i] = 1; 
                }
                printf("\n¡Lote de productos registrado con éxito!\n");
                break;

            case 2:
                printf("\n--- EDITAR PRODUCTO ---\n");
                printf("Ingrese el nombre del producto que desea modificar: ");
                scanf("%29[^\n]", nombre_buscar);
                while (getchar() != '\n');
                
                encontrado = 0;
                indice_encontrado = -1;
                for (int i = 0; i < MAX_PROD; i++) {
                    if (estado_registro[i] == 1 && compararTextos(nombres[i], nombre_buscar)) {
                        encontrado = 1;
                        indice_encontrado = i;
                        break; 
                    }
                }
                
                if (encontrado) {
                    printf("\nProducto localizado. Ingrese los nuevos valores:\n");
                    printf("Nuevo Nombre: ");
                    scanf("%29[^\n]", nombres[indice_encontrado]);
                    while (getchar() != '\n');
                    
                    printf("Nueva Cantidad: ");
                    scanf("%d", &cantidades[indice_encontrado]);
                    
                    printf("Nuevo Tiempo Unitario: ");
                    scanf("%f", &tiempos[indice_encontrado]);
                    
                    printf("Nuevo Recurso Unitario: ");
                    scanf("%f", &recursos[indice_encontrado]);
                    while (getchar() != '\n');
                    
                    printf("\n¡Datos actualizados correctamente!\n");
                } else {
                    printf("\nError: El producto '%s' no existe en el sistema.\n", nombre_buscar);
                }
                break;

            case 3:
                printf("\n--- ELIMINAR PRODUCTO ---\n");
                printf("Ingrese el nombre del producto que desea eliminar: ");
                scanf("%29[^\n]", nombre_buscar);
                while (getchar() != '\n');
                
                encontrado = 0;
                indice_encontrado = -1;
                for (int i = 0; i < MAX_PROD; i++) {
                    if (estado_registro[i] == 1 && compararTextos(nombres[i], nombre_buscar)) {
                        encontrado = 1;
                        indice_encontrado = i;
                        break;
                    }
                }
                
                if (encontrado) {
                    nombres[indice_encontrado][0] = '\0';
                    cantidades[indice_encontrado] = 0;
                    tiempos[indice_encontrado] = 0.0;
                    recursos[indice_encontrado] = 0.0;
                    estado_registro[indice_encontrado] = 0; 
                    
                    printf("\n¡El producto ha sido eliminado del sistema de optimización!\n");
                } else {
                    printf("\nError: El producto '%s' no fue encontrado.\n", nombre_buscar);
                }
                break;

            case 4:
                printf("\n--- ANÁLISIS DE OPTIMIZACIÓN Y FACTIBILIDAD ---\n");
                float tiempo_total_necesario = 0;
                float recursos_totales_necesarios = 0;
                int productos_activos = 0;
                for (int i = 0; i < MAX_PROD; i++) {
                    if (estado_registro[i] == 1) {
                        tiempo_total_necesario += (cantidades[i] * tiempos[i]);
                        recursos_totales_necesarios += (cantidades[i] * recursos[i]);
                        productos_activos++;
                    }
                }
                
                if (productos_activos == 0) {
                    printf("No hay productos registrados para evaluar la planta.\n");
                } else {
                    printf("\nRESULTADOS LOGÍSTICOS CALCULADOS:\n");
                    printf("-> Tiempo Total Requerido: %.2f horas / Límite: %.2f horas\n", 
                           tiempo_total_necesario, limite_tiempo);
                    printf("-> Materia Prima Requerida: %.2f unidades / Límite: %.2f unidades\n", 
                           recursos_totales_necesarios, limite_recursos);
                    if (tiempo_total_necesario <= limite_tiempo && recursos_totales_necesarios <= limite_recursos) {
                        printf("\n[VERDICTO]: ¡SÍ FACTIBLE! La fábrica cuenta con la capacidad para cumplir con la demanda.\n");
                    } else {
                        printf("\n[VERDICTO]: ¡NO FACTIBLE! La demanda excede los recursos o el tiempo de producción de la planta.\n");
                    }
                }
                break;

            case 5:
                printf("\nSaliendo del programa. ¡Buena suerte en la entrega, equipo!\n");
                break;

            default:
                printf("\nOpción no válida. Por favor, intente de nuevo.\n");
        }
    } while (opcion != 5);

    return 0;
}
