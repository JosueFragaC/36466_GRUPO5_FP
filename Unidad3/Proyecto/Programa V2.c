// Programa calculo de un viaje interprovincial con registro de usuario
// Realizado por el grupo 5
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

/* REQ008: Estructura de datos del usuario / conductor */
typedef struct {
    char apellidos[50];
    char nombres[50];
    char placaVehiculo[15];
    char rutaOrigenDestino[80];
    int registrado;
} UsuarioViaje;
void limpiarBuffer(void);
void leerTextoObligatorio(const char mensaje[], char destino[], size_t tam);
void ingresarDatosUsuario(UsuarioViaje *u);
int main(void) {
    int opcion;
    int datosViajeListos = 0;
    UsuarioViaje usuario = {"", "", "", "", 0};
    // Variables del viaje (REQ002, REQ003, REQ005)
    float distancia = 0;
    float rendimiento = 0;
    float precioDiesel = 0;
    // Variables de gastos (REQ006, REQ007 y gastos adicionales)
    float mantenimiento = 0;
    float neumaticos = 0;
    float gastosExtra = 0;
    float porcentajeGanancia = 0;

    // Variables de resultados (REQ004 y tarifa final)
    float litrosNecesarios = 0;
    float costoCombustible = 0;
    float costoTotalOperativo = 0;
    float ganancia = 0;
    float tarifaFinal = 0;

    printf("   CALCULADORA DE FLETES INTERPROVINCIALES        \n");

    // REQ001: Menu principal con do-while y switch
    do {
        printf("\n--- MENU PRINCIPAL ---\n");
        printf("1. Ingresar datos del conductor\n");
        printf("2. Ingresar datos del viaje (distancia y diesel)\n");
        printf("3. Ingresar gastos (mantenimiento, neumaticos y extras)\n");
        printf("4. Calcular costos y tarifa referencial\n");
        printf("5. Salir\n");
        printf("Seleccione una opcion: ");

        if (scanf("%d", &opcion) != 1) {
            limpiarBuffer(); // No permite que se ingrese letras
            opcion = 0;
        } else {
            limpiarBuffer();
        }

        switch (opcion) {
            case 1:
                ingresarDatosUsuario(&usuario);
                break;

            case 2:
                printf("\n--- DATOS DEL RECORRIDO ---\n");
                // REQ002 y REQ005: Distancia mayor a 0 usando while
                printf("Ingrese la distancia del viaje (km): ");
                while (scanf("%f", &distancia) != 1 || distancia <= 0) {
                    limpiarBuffer();
                    printf("Error: no puede ingresar una distancia negativa, cero o letras.\n");
                    printf("Ingrese nuevamente la distancia (km): ");
                }
                limpiarBuffer();

                // REQ003: Rendimiento mayor a 0
                printf("Ingrese el rendimiento del camion (km por litro): ");
                while (scanf("%f", &rendimiento) != 1 || rendimiento <= 0) {
                    limpiarBuffer();
                    printf("Error: el rendimiento debe ser un numero mayor a cero.\n");
                    printf("Ingrese nuevamente el rendimiento (km/l): ");
                }
                limpiarBuffer();

                // REQ003: Precio del diesel mayor a 0
                printf("Ingrese el precio actual del litro de diesel ($): ");
                while (scanf("%f", &precioDiesel) != 1 || precioDiesel <= 0) {
                    limpiarBuffer();
                    printf("Error: el precio debe ser un numero mayor a cero.\n");
                    printf("Ingrese nuevamente el precio del diesel ($): ");
                }
                limpiarBuffer();

                datosViajeListos = 1;
                printf("Datos del viaje guardados correctamente.\n");
                break;

            case 3: {
                int cantidadExtras, i;
                float gasto;
                printf("\n--- GASTOS OPERATIVOS ---\n");

                // REQ006: Mantenimiento (no negativo)
                printf("Ingrese el gasto de mantenimiento del recorrido ($): ");
                while (scanf("%f", &mantenimiento) != 1 || mantenimiento < 0) {
                    limpiarBuffer();
                    printf("Error: el gasto no puede ser negativo. Intente de nuevo ($): ");
                }
                limpiarBuffer();

                // REQ007: Desgaste de neumaticos (no negativo)
                printf("Ingrese el valor estimado por desgaste de neumaticos ($): ");
                while (scanf("%f", &neumaticos) != 1 || neumaticos < 0) {
                    limpiarBuffer();
                    printf("Error: el valor no puede ser negativo. Intente de nuevo ($): ");
                }
                limpiarBuffer();

                // Uso de FOR para sumar varios gastos extra (peajes, comida, etc.)
                printf("Cuantos gastos adicionales tuvo en la ruta (peajes, viaticos, etc.)?: ");
                while (scanf("%d", &cantidadExtras) != 1 || cantidadExtras < 0) {
                    limpiarBuffer();
                    printf("Error: ingrese un numero entero mayor o igual a 0: ");
                }
                limpiarBuffer();

                gastosExtra = 0;
                for (i = 1; i <= cantidadExtras; i++) {
                    printf("  Ingrese el monto del gasto adicional #%d ($): ", i);
                    while (scanf("%f", &gasto) != 1 || gasto < 0) {
                        limpiarBuffer();
                        printf("  Error: el gasto no puede ser negativo. Ingrese de nuevo ($): ");
                    }
                    limpiarBuffer();
                    gastosExtra = gastosExtra + gasto;
                }

                printf("Gastos guardados correctamente.\n");
                break;
            }

            case 4:
                if (datosViajeListos == 0) {
                    printf("\nPrimero debe ingresar los datos del viaje en la opcion 2.\n");
                } else {
                    printf("\n--- PORCENTAJE DE GANANCIA ---\n");
                    printf("Ingrese el porcentaje de ganancia deseado (ej. 20 para 20%%): ");
                    while (scanf("%f", &porcentajeGanancia) != 1 || porcentajeGanancia < 0) {
                        limpiarBuffer();
                        printf("Error: el porcentaje no puede ser negativo. Intente de nuevo: ");
                    }
                    limpiarBuffer();

                    // REQ004: Calculo de litros y costo de combustible
                    litrosNecesarios = distancia / rendimiento;
                    costoCombustible = litrosNecesarios * precioDiesel;

                    // Calculo de costo operativo total y tarifa final
                    costoTotalOperativo = costoCombustible + mantenimiento + neumaticos + gastosExtra;
                    ganancia = costoTotalOperativo * (porcentajeGanancia / 100.0f);
                    tarifaFinal = costoTotalOperativo + ganancia;

                    printf("\n==================================================\n");
                    printf("               RESUMEN DEL VIAJE                  \n");
                    printf("==================================================\n");
                    if (usuario.registrado) {
                        printf("Conductor / Usuario:         %s %s\n", usuario.nombres, usuario.apellidos);
                        printf("Placa del vehiculo:          %s\n", usuario.placaVehiculo);
                        printf("Ruta (Origen - Destino):     %s\n", usuario.rutaOrigenDestino);
                        printf("--------------------------------------------------\n");
                    }
                    printf("Distancia recorrida:         %.2f km\n", distancia);
                    printf("Litros de diesel necesarios: %.2f litros\n", litrosNecesarios);
                    printf("Costo de combustible:        $%.2f\n", costoCombustible);
                    printf("Gasto de mantenimiento:      $%.2f\n", mantenimiento);
                    printf("Desgaste de neumaticos:      $%.2f\n", neumaticos);
                    printf("Otros gastos adicionales:    $%.2f\n", gastosExtra);
                    printf("--------------------------------------------------\n");
                    printf("Costo operativo total:       $%.2f\n", costoTotalOperativo);
                    printf("Ganancia (%.1f%%):            $%.2f\n", porcentajeGanancia, ganancia);
                    printf("TARIFA REFERENCIAL FINAL:    $%.2f\n", tarifaFinal);
                    printf("==================================================\n");
                }
                break;

            case 5:
                printf("\nSaliendo del programa. Buen viaje!\n");
                break;

            default:
                printf("\nOpcion invalida. Por favor elija entre 1 y 5.\n");
                break;
        }
    } while (opcion != 5);

    return 0;
}

void limpiarBuffer(void) {
    int c;
    while ((c = getchar()) != '\n' && c != EOF) {
        /* Descarta caracteres restantes */
    }
}
void leerTextoObligatorio(const char mensaje[], char destino[], size_t tam) {
    do {
        printf("%s", mensaje);
        if (fgets(destino, (int)tam, stdin) != NULL) {
            destino[strcspn(destino, "\n")] = '\0';
        } else {
            destino[0] = '\0';
            limpiarBuffer();
        }

        if (strlen(destino) == 0) {
            printf("ERROR: Este campo no puede quedar vacio.\n");
        }
    } while (strlen(destino) == 0);
}
void ingresarDatosUsuario(UsuarioViaje *u) {
    size_t i;
    printf("\n--- DATOS DEL USUARIO / CONDUCTOR ---\n");
    leerTextoObligatorio("Ingrese nombres: ", u->nombres, sizeof(u->nombres));
    leerTextoObligatorio("Ingrese apellidos: ", u->apellidos, sizeof(u->apellidos));
    leerTextoObligatorio("Ingrese placa del vehiculo (ej. PBX-1234): ", u->placaVehiculo, sizeof(u->placaVehiculo));

    for (i = 0; u->placaVehiculo[i] != '\0'; i++) {
        u->placaVehiculo[i] = (char)toupper((unsigned char)u->placaVehiculo[i]);
    }

    leerTextoObligatorio("Ingrese ruta interprovincial (ej. Quito - Guayaquil): ",
                         u->rutaOrigenDestino, sizeof(u->rutaOrigenDestino));
    u->registrado = 1;
    printf("Datos del usuario guardados correctamente.\n");
}
