//Programa calculo de un viaje
//Realizado por el grupo 5
//Primera version
#include <stdio.h>
int main() {
    int opcion;
    int datosViajeListos = 0;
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
    printf("==================================================\n");
    printf("   CALCULADORA DE FLETES INTERPROVINCIALES (G5)   \n");
    printf("==================================================\n");
    // REQ001: Menu principal con do-while y switch
    do {
        printf("\n--- MENU PRINCIPAL ---\n");
        printf("1. Ingresar datos del viaje (distancia y diesel)\n");
        printf("2. Ingresar gastos (mantenimiento, neumaticos y extras)\n");
        printf("3. Calcular costos y tarifa referencial\n");
        printf("4. Salir\n");
        printf("Seleccione una opcion: ");

        if (scanf("%d", &opcion) != 1) {
            while (getchar() != '\n'); // No permite que se ingrese letras
            opcion = 0;
        }
        switch (opcion) {
            case 1:
                printf("\n--- DATOS DEL RECORRIDO ---\n");
                // REQ002 y REQ005: Distancia mayor a 0 usando while
                printf("Ingrese la distancia del viaje (km): ");
                while (scanf("%f", &distancia) != 1 || distancia <= 0) {
                    while (getchar() != '\n');
                    printf("Error: no puede ingresar una distancia negativa, cero o letras.\n");
                    printf("Ingrese nuevamente la distancia (km): ");
                }
                // REQ003: Rendimiento mayor a 0
                printf("Ingrese el rendimiento del camion (km por litro): ");
                while (scanf("%f", &rendimiento) != 1 || rendimiento <= 0) {
                    while (getchar() != '\n');
                    printf("Error: el rendimiento debe ser un numero mayor a cero.\n");
                    printf("Ingrese nuevamente el rendimiento (km/l): ");
                }
                // REQ003: Precio del diesel mayor a 0
                printf("Ingrese el precio actual del litro de diesel ($): ");
                while (scanf("%f", &precioDiesel) != 1 || precioDiesel <= 0) {
                    while (getchar() != '\n');
                    printf("Error: el precio debe ser un numero mayor a cero.\n");
                    printf("Ingrese nuevamente el precio del diesel ($): ");
                }
                datosViajeListos = 1;
                printf("Datos del viaje guardados correctamente.\n");
                break;
            case 2: {
                int cantidadExtras, i;
                float gasto;
                printf("\n--- GASTOS OPERATIVOS ---\n");
                // REQ006: Mantenimiento (no negativo)
                printf("Ingrese el gasto de mantenimiento del recorrido ($): ");
                while (scanf("%f", &mantenimiento) != 1 || mantenimiento < 0) {
                    while (getchar() != '\n');
                    printf("Error: el gasto no puede ser negativo. Intente de nuevo ($): ");
                }
                // REQ007: Desgaste de neumaticos (no negativo)
                printf("Ingrese el valor estimado por desgaste de neumaticos ($): ");
                while (scanf("%f", &neumaticos) != 1 || neumaticos < 0) {
                    while (getchar() != '\n');
                    printf("Error: el valor no puede ser negativo. Intente de nuevo ($): ");
                }
                // Uso de FOR para sumar varios gastos extra (peajes, comida, etc.)
                printf("Cuantos gastos adicionales tuvo en la ruta (peajes, viaticos, etc.)?: ");
                while (scanf("%d", &cantidadExtras) != 1 || cantidadExtras < 0) {
                    while (getchar() != '\n');
                    printf("Error: ingrese un numero entero mayor o igual a 0: ");
                }
                gastosExtra = 0;
                for (i = 1; i <= cantidadExtras; i++) {
                    printf("  Ingrese el monto del gasto adicional #%d ($): ", i);
                    while (scanf("%f", &gasto) != 1 || gasto < 0) {
                        while (getchar() != '\n');
                        printf("  Error: el gasto no puede ser negativo. Ingrese de nuevo ($): ");
                    }
                    gastosExtra = gastosExtra + gasto;
                }
                printf("Gastos guardados correctamente.\n");
                break;
            }
            case 3:
                if (datosViajeListos == 0) {
                    printf("\nPrimero debe ingresar los datos del viaje en la opcion 1.\n");
                } else {
                    printf("\n--- PORCENTAJE DE GANANCIA ---\n");
                    printf("Ingrese el porcentaje de ganancia deseado (ej. 20 para 20%%): ");
                    while (scanf("%f", &porcentajeGanancia) != 1 || porcentajeGanancia < 0) {
                        while (getchar() != '\n');
                        printf("Error: el porcentaje no puede ser negativo. Intente de nuevo: ");
                    }
                    // REQ004: Calculo de litros y costo de combustible
                    litrosNecesarios = distancia / rendimiento;
                    costoCombustible = litrosNecesarios * precioDiesel;
                    // Calculo de costo operativo total y tarifa final
                    costoTotalOperativo = costoCombustible + mantenimiento + neumaticos + gastosExtra;
                    ganancia = costoTotalOperativo * (porcentajeGanancia / 100.0);
                    tarifaFinal = costoTotalOperativo + ganancia;
                    printf("\n==================================================\n");
                    printf("               RESUMEN DEL VIAJE                  \n");
                    printf("==================================================\n");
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
            case 4:
                printf("\nSaliendo del programa. Buen viaje!\n");
                break;
            default:
                printf("\nOpcion invalida. Por favor elija entre 1 y 4.\n");
                break;
        }
    } while (opcion != 4);

    return 0;
}
