#include <stdio.h>
#include <string.h>

struct ZonaUrbana {
    char nombre[50];
    float nivelActual;
    float historial[30];
    float temperatura;
    float humedad;
    float viento;
};

float predecir(struct ZonaUrbana *zona) {
    float suma = 0;
    float prediccion = 0;
    
    for(int i = 0; i < 29; i++) {
        suma = suma + zona->historial[i];
    }
    suma = suma + (zona->historial[29] * 2);
    prediccion = suma / 31;
    
    if (zona->viento > 10.0) {
        prediccion = prediccion * 0.90; 
    } else {
        prediccion = prediccion * 1.10; 
    }
    
    return prediccion;
}
void evaluarAlerta(float prediccion, char *mensajeAlerta) {
    if (prediccion <= 50.0) {
        strcpy(mensajeAlerta, "Normal. Se permiten actividades al aire libre.");
    } else {
        strcpy(mensajeAlerta, "ALERTA: Reducir trafico vehicular en la zona.");
    }
}
void guardarRegistroHistorico(struct ZonaUrbana *zona, float prediccion, char *alerta) {
    FILE *archivo = fopen("registro_historico.txt", "a");
    
    if (archivo == NULL) {
        printf("[!] Error al abrir la base de datos historica.\n");
        return;
    }
    fprintf(archivo, "ZONA: %s | Nivel: %.2f | Temp: %.1f | Humedad: %.1f | Viento: %.1f\n", 
            zona->nombre, zona->nivelActual, zona->temperatura, zona->humedad, zona->viento);
            
    fprintf(archivo, ">>> Prediccion: %.2f | Recomendacion: %s\n", prediccion, alerta);
            
    fclose(archivo);
}

void ingresarDatos(struct ZonaUrbana *ciudad, int *contador) {
    if (*contador < 5) {
        printf("\n--- Ingresando Zona %d ---\n", *contador + 1);
        
        printf("Nombre de la zona (Ej: UDLA): ");
        scanf(" %[^\n]", ciudad[*contador].nombre); 
        
        printf("Nivel de contaminacion actual: ");
        scanf("%f", &ciudad[*contador].nivelActual);
        
        printf("Temperatura actual: ");
        scanf("%f", &ciudad[*contador].temperatura);
        
        printf("Humedad actual: ");
        scanf("%f", &ciudad[*contador].humedad);
        
        printf("Velocidad del viento: ");
        scanf("%f", &ciudad[*contador].viento);
        
        for(int i = 0; i < 30; i++) {
            ciudad[*contador].historial[i] = ciudad[*contador].nivelActual - (30 - i) + 10;
        }
        ciudad[*contador].historial[29] = ciudad[*contador].nivelActual;
        
        float prediccionActual = predecir(&ciudad[*contador]);
        char alertaActual[100];
        evaluarAlerta(prediccionActual, alertaActual);
        
        guardarRegistroHistorico(&ciudad[*contador], prediccionActual, alertaActual);
        
        (*contador)++; 
        printf("!Datos guardados con exito en el sistema y en el historial!\n");
        
    } else {
        printf("\n[!] Ya ingresaste el limite maximo de 5 zonas permitidas.\n");
    }
}

void generarReporte(struct ZonaUrbana *ciudad, int contador) {
    if (contador == 0) {
        printf("\n[!] Error: Debes ingresar al menos una zona antes de generar el reporte.\n");
        return; 
    } 
    
    printf("\nGenerando reporte en 'reporte_EcoZI.txt'\n");
    
    FILE *archivo = fopen("reporte_EcoZI.txt", "w");
    
    if (archivo == NULL) {
        printf("Error al crear el archivo.\n");
        return; 
    }
    
    fprintf(archivo, " REPORTE DE CONTAMINACION EcoZI AIR \n");
    fprintf(archivo, "Proyecto Universitario - Programacion 1\n\n");
    
    for(int i = 0; i < contador; i++) {
        float prediccion = predecir(&ciudad[i]);
        char alerta[100];
        evaluarAlerta(prediccion, alerta);
        
        fprintf(archivo, "ZONA: %s\n", ciudad[i].nombre);
        fprintf(archivo, "Nivel Actual: %.2f\n", ciudad[i].nivelActual);
        fprintf(archivo, "Clima -> Temp: %.1f C | Humedad: %.1f %% | Viento: %.1f km/h\n", ciudad[i].temperatura, ciudad[i].humedad, ciudad[i].viento);
        fprintf(archivo, "Prediccion 24H: %.2f\n", prediccion);
        fprintf(archivo, "Recomendacion: %s\n", alerta);
    }
    
    fclose(archivo);
    printf("!Reporte generado exitosamente! Saliendo del programa...\n");
}

int main() {
    struct ZonaUrbana ciudad[5]; 
    int opcion = 0;
    int zonasIngresadas = 0; 

    printf("   SISTEMA EcoZI AIR \n");
    printf("   Creadores: Andy, Mateo y David\n");

    do {
        printf("\n MENU PRINCIPAL \n");
        printf("1. Ingresar datos de una nueva zona (Max. 5)\n");
        printf("2. Generar reporte TXT y salir\n");
        printf("Elige una opcion: ");
        scanf("%d", &opcion);

        if (opcion == 1) {
            ingresarDatos(ciudad, &zonasIngresadas);
        } else if (opcion == 2) {
            generarReporte(ciudad, zonasIngresadas);
        } else {
            printf("\n[!] Opcion no valida. Intente de nuevo.\n");
        }
        
    } while(opcion != 2);

    return 0;
}