/**
 * Jorge Bravo - 202131782
 * Practica No. 3 - Exclusión Mutua
 */

#include <stdio.h>
#include <pthread.h>
#include <stdbool.h>
#include <unistd.h>
#include <stdlib.h>
#include <string.h>

// Variables compartidas (Algoritmo de Turno Estricto)
int turno = 0;              // 0 = Sucursal 1, 1 = Sucursal 2
bool sucursal1_activa = true;
bool sucursal2_activa = true;
int contador_pedidos_s1 = 0;
int contador_pedidos_s2 = 0;
bool sistema_activo = true;

// Función para limpiar buffer de entrada
void limpiar_buffer() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

// Función para mostrar el estado actual del sistema
void mostrar_estado(int ciclo) {
    printf("\n╔════════════════════════════════════════════════════════════╗\n");
    printf("║ CICLO: %-3d  |  TURNO: Sucursal %-1d                           ║\n", ciclo, turno + 1);
    printf("╠════════════════════════════════════════════════════════════╣\n");
    printf("║ Sucursal 1: %-10s | Pedidos: %-3d                      ║\n",
           sucursal1_activa ? "ACTIVA" : "MANTENIMIENTO", contador_pedidos_s1);
    printf("║ Sucursal 2: %-10s | Pedidos: %-3d                      ║\n",
           sucursal2_activa ? "ACTIVA" : "MANTENIMIENTO", contador_pedidos_s2);
    printf("╚════════════════════════════════════════════════════════════╝\n");
}








void* sucursal_1(void* arg) {
    int ciclo_local = 0;

    while (sistema_activo && sucursal1_activa) {
        ciclo_local++;

        printf("\n[S1] Ciclo %d - Esperando turno (turno actual: %d)...\n", ciclo_local, turno);

        // Espera activa - Algoritmo de turno estricto
        while (turno != 0 && sistema_activo && sucursal1_activa) {
            // Espera activa - Consume CPU pero demuestra el problema
            usleep(10000); // Pequeña pausa para no saturar la CPU
        }

        if (!sistema_activo || !sucursal1_activa) break;

        mostrar_estado(ciclo_local);

        printf("\n╔══════════ SUCURSAL 1 - OPERANDO ════════╗\n");
        printf("║ 1. Realizar pedido                      ║\n");
        printf("║ 2. Finalizar sin pedido                 ║\n");
        printf("║ 3. ENTRAR EN MANTENIMIENTO (FALLA)      ║\n");
        printf("╚═════════════════════════════════════════╝\n");
        printf("Seleccione opción: ");

        int opcion;
        if (scanf("%d", &opcion) != 1) {
            printf("[ERROR] Entrada inválida. Debe ingresar un número.\n");
            limpiar_buffer();
            turno = 1; // Ceder turno para no bloquear
            continue;
        }

        switch(opcion) {
            case 1:
                printf("[S1] Procesando pedido...\n");
                contador_pedidos_s1++;
                printf("[S1] Pedido realizado exitosamente. Total pedidos: %d\n", contador_pedidos_s1);
                break;
            case 2:
                printf("[S1] Operación finalizada sin realizar pedido.\n");
                break;
            case 3:
                printf("\n╔════════════════════════════════════════════════════════════╗\n");
                printf("║ [FALLA CRÍTICA] Sucursal 1 entra en MANTENIMIENTO          ║\n");
                printf("║ [ERROR DISEÑO] No se cede el turno a Sucursal 2            ║\n");
                printf("║ [BLOQUEO] Sucursal 2 quedará bloqueada indefinidamente     ║\n");
                printf("╚════════════════════════════════════════════════════════════╝\n");
                sucursal1_activa = false;
                sistema_activo = false;
                pthread_exit(NULL);
                break;
            default:
                printf("[ERROR] Opción inválida. Intente nuevamente.\n");
        }

        printf("[S1] Transfiriendo prioridad a Sucursal 2...\n");
        turno = 1;  // Ceder el turno a la otra sucursal
        printf("\n\n\n\n\n");
        sleep(1);
    }

    printf("\n[S1] Hilo finalizado.\n");
    return NULL;
}










void* sucursal_2(void* arg) {
    int ciclo_local = 0;

    while (sistema_activo && sucursal2_activa) {
        ciclo_local++;

        printf("\n[S2] Ciclo %d - Esperando turno (turno actual: %d)...\n", ciclo_local, turno);

        // Espera activa - Aquí ocurre el BLOQUEO si S1 no cede el turno
        while (turno != 1 && sistema_activo) {
            if (!sucursal1_activa) {
                // DEMOSTRACIÓN DE LA FALLA: S2 queda bloqueado para siempre
                printf("\n╔════════════════════════════════════════════════════════════╗\n");
                printf("║ [BLOQUEO DETECTADO] Sucursal 2 en ESPERA ACTIVA            ║\n");
                printf("║ Turno actual: %d | Turno esperado: 1                       ║\n", turno);
                printf("║ Sucursal 1 está en MANTENIMIENTO y NO cedió el turno       ║\n");
                printf("║ El sistema ha quedado BLOQUEADO INDEFINIDAMENTE            ║\n");
                printf("║ Presione Ctrl+C para finalizar la simulación               ║\n");
                printf("╚════════════════════════════════════════════════════════════╝\n");
                sleep(2); // Mostrar mensaje cada 2 segundos mientras está bloqueado
            }
            usleep(10000);
        }

        if (!sistema_activo || !sucursal2_activa) break;

        mostrar_estado(ciclo_local);

        printf("\n╔══════════ SUCURSAL 2 - OPERANDO ════════╗\n");
        printf("║ 1. Realizar pedido                      ║\n");
        printf("║ 2. Finalizar sin pedido                 ║\n");
        printf("╚═════════════════════════════════════════╝\n");
        printf("Seleccione opción: ");

        int opcion;
        if (scanf("%d", &opcion) != 1) {
            printf("[ERROR] Entrada inválida. Debe ingresar un número.\n");
            limpiar_buffer();
            turno = 0;
            continue;
        }

        switch(opcion) {
            case 1:
                printf("[S2] Procesando pedido...\n");
                contador_pedidos_s2++;
                printf("[S2] Pedido realizado exitosamente. Total pedidos: %d\n", contador_pedidos_s2);
                break;
            case 2:
                printf("[S2] Operación finalizada sin realizar pedido.\n");
                break;
            default:
                printf("[ERROR] Opción inválida. Intente nuevamente.\n");
        }

        printf("[S2] Regresando prioridad a Sucursal 1...\n");
        turno = 0;  // Regresar el turno a S1

        // espacios para legibilidad :3
        printf("\n\n\n\n\n");
        sleep(1);
    }

    printf("\n[S2] Hilo finalizado.\n");
    return NULL;
}











int main() {
    pthread_t hilo1, hilo2;
    int escenario;

    printf("\nSELECCIONE ESCENARIO A EJECUTAR:\n");
    printf("┌─────────────────────────────────────────────────────────┐\n");
    printf("│ 1. Escenario NORMAL                                     │\n");
    printf("│    - Ambas sucursales operan correctamente              │\n");
    printf("│    - Alternancia perfecta de turnos                     │\n");
    printf("│    - Simulación de 5 ciclos completos                   │\n");
    printf("├─────────────────────────────────────────────────────────┤\n");
    printf("│ 2. Escenario con FALLA (DEMOSTRACIÓN)                   │\n");
    printf("│    - Sucursal 1 entra en mantenimiento sin ceder turno  │\n");
    printf("│    - Sucursal 2 queda BLOQUEADA indefinidamente         │\n");
    printf("│    - Se demuestra la falla crítica del algoritmo        │\n");
    printf("└─────────────────────────────────────────────────────────┘\n");
    printf("Opción: ");

    if (scanf("%d", &escenario) != 1) {
        printf("Error: Entrada inválida.\n");
        return 1;
    }

    if (escenario == 2) {
        printf("\n╔════════════════════════════════════════════════════════════════╗\n");
        printf("║ [DEMOSTRACIÓN DE FALLA]                                        ║\n");
        printf("║ Cuando S1 entre en mantenimiento, NO cederá el turno           ║\n");
        printf("║ S2 quedará en ESPERA ACTIVA (busy waiting) para siempre        ║\n");
        printf("║ Este es el ERROR CRÍTICO del Algoritmo 1                       ║\n");
        printf("╚════════════════════════════════════════════════════════════════╝\n");
        sleep(2);
    } else {
        printf("\n[Escenario Normal] Ejecutando simulación con alternancia correcta...\n");
        printf("[INFO] La simulación terminará automáticamente después de 5 ciclos\n");
    }

    // espacios para legibilidad :3
    printf("\n\n\n\n\n");

    // Crear hilos
    pthread_create(&hilo1, NULL, sucursal_1, NULL);
    pthread_create(&hilo2, NULL, sucursal_2, NULL);

    if (escenario == 1) {
        // Escenario normal: dejar ejecutar por tiempo limitado
        sleep(30); // Suficiente para varios ciclos
        sistema_activo = false;
        printf("\n[FIN] Simulación normal finalizada.\n");
    }

    // Esperar a que los hilos terminen
    pthread_join(hilo1, NULL);
    pthread_join(hilo2, NULL);

    printf("\n\n\n\n\n");
    printf("\n╔════════════════════════════════════════════════════════════════╗\n");
    printf("║                    RESUMEN DE LA SIMULACIÓN                    ║\n");
    printf("╠════════════════════════════════════════════════════════════════╣\n");
    printf("║ Total pedidos Sucursal 1: %-3d                                  ║\n", contador_pedidos_s1);
    printf("║ Total pedidos Sucursal 2: %-3d                                  ║\n", contador_pedidos_s2);
    printf("╚════════════════════════════════════════════════════════════════╝\n");

    return 0;
}