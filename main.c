#include <stdio.h>
    #include <string.h>

    #define ESTUDIANTES 5
    #define ASIGNATURAS 3
    #define MAX_NOMBRE 20  

    // Limpia el resto de la línea después de un scanf
    void limpiar_buffer() {
        int c;
        while ((c = getchar()) != '\n' && c != EOF) { }
    }

   
    void leer_nombre(char *dest, size_t max) {
        while (1) {
            if (fgets(dest, (int)max, stdin) == NULL) {
              
                dest[0] = '\0';
                return;
            }
            size_t len = strcspn(dest, "\n");
            if (dest[len] == '\n') {
               
                dest[len] = '\0';
            } else {
                
                limpiar_buffer();
                printf("   Máximo %zu caracteres. Intenta de nuevo: ", max - 1);
                continue;
            }

           
            if (len > max - 1) {
                printf("    Máximo %zu caracteres. Intenta de nuevo: ", max - 1);
                continue;
            }

            return;
        }
    }

    int main(void) {
        char nombres[5][20] = {{0}};
        char asignaturas[3][20] = {{0}}; 
        float calificaciones[5][3] = {{0}};
        float promedioEstudiante[5] = {0};
        float promedioAsignatura[3] = {0};
        float maxEstudiante[5] = {0}, minEstudiante[5] = {0};
        float maxAsignatura[3] = {0}, minAsignatura[3] = {0};
        int aprobados[3] = {0}, reprobados[3] = {0};
        int nombresIngresados = 0;
        int datosIngresados = 0;
        int opcion;

        // Asignaturas predeterminadas
        for (int j = 0; j < ASIGNATURAS; j++) {
            snprintf(asignaturas[j], MAX_NOMBRE, "Asignatura %d", j + 1);
        }

        do {
            printf("\n===== MENÚ PRINCIPAL =====\n");
            printf("1. Ingresar nombres de estudiantes\n");
            printf("2. Ingresar calificaciones\n");
            printf("3. Mostrar reporte\n");
            printf("4. Salir\n");
            printf("Seleccione una opción: ");
            if (scanf("%d", &opcion) != 1) {
                printf("Entrada inválida.\n");
                limpiar_buffer();
                continue;
            }
            limpiar_buffer();

            switch (opcion) {
                case 1: {
                    printf("\n--- Ingresar nombres de estudiantes (máx. %d caracteres) ---\n", MAX_NOMBRE - 1);
                    for (int i = 0; i < ESTUDIANTES; i++) {
                        printf("Estudiante %d: ", i + 1);
                        leer_nombre(nombres[i], MAX_NOMBRE);

                        // Si ingresó vacío, asignar un nombre por defecto
                        if (nombres[i][0] == '\0') {
                            snprintf(nombres[i], MAX_NOMBRE, "Estudiante %d", i + 1);
                        }
                    }
                    nombresIngresados = 1;
                    break;
                }

                case 2: {
                    if (!nombresIngresados) {
                        printf("\nPrimero debes ingresar los nombres de los estudiantes (opción 1).\n");
                        break;
                    }
                    printf("\n--- Ingresar calificaciones ---\n");
                    for (int i = 0; i < ESTUDIANTES; i++) {
                        if (nombres[i][0] == '\0') {
                            snprintf(nombres[i], MAX_NOMBRE, "Estudiante %d", i + 1);
                        }
                        printf("Calificaciones de %s:\n", nombres[i]);
                        for (int j = 0; j < ASIGNATURAS; j++) {
                            float nota;
                            while (1) {
                                printf("  %s (0 a 10): ", asignaturas[j]);
                                if (scanf("%f", &nota) != 1) {
                                    printf("    Entrada inválida. Intenta de nuevo.\n");
                                    limpiar_buffer();
                                    continue;
                                }
                                limpiar_buffer();
                                if (nota < 0 || nota > 10) {
                                    printf("    ¡Calificación inválida! Debe estar entre 0 y 10.\n");
                                    continue;
                                }
                                break;
                            }
                            calificaciones[i][j] = nota;
                        }
                    }
                    datosIngresados = 1;
                    break;
                }

                case 3: {
                    if (!datosIngresados) {
                        printf("\nPrimero debes ingresar las calificaciones (opción 2).\n");
                        break;
                    }

                    // Inicializar promedios y extremos
                    for (int j = 0; j < ASIGNATURAS; j++) {
                        promedioAsignatura[j] = 0;
                        aprobados[j] = 0;
                        reprobados[j] = 0;
                        maxAsignatura[j] = calificaciones[0][j];
                        minAsignatura[j] = calificaciones[0][j];
                    }

                    // Calcular promedios y extremos
                    for (int i = 0; i < ESTUDIANTES; i++) {
                        float suma = 0;
                        maxEstudiante[i] = calificaciones[i][0];
                        minEstudiante[i] = calificaciones[i][0];

                        for (int j = 0; j < ASIGNATURAS; j++) {
                            float nota = calificaciones[i][j];
                            suma += nota;

                            if (nota > maxEstudiante[i]) maxEstudiante[i] = nota;
                            if (nota < minEstudiante[i]) minEstudiante[i] = nota;

                            promedioAsignatura[j] += nota;

                            if (nota >= 6) aprobados[j]++;
                            else reprobados[j]++;

                            if (nota > maxAsignatura[j]) maxAsignatura[j] = nota;
                            if (nota < minAsignatura[j]) minAsignatura[j] = nota;
                        }
                        promedioEstudiante[i] = suma / ASIGNATURAS;
                    }

                    for (int j = 0; j < ASIGNATURAS; j++) {
                        promedioAsignatura[j] /= ESTUDIANTES;
                    }

                    // Reporte "en caída"
                    printf("\n===== REPORTE POR ESTUDIANTE =====\n");
                    for (int i = 0; i < ESTUDIANTES; i++) {
                        printf("\nEstudiante: %s\n", nombres[i]);
                        for (int j = 0; j < ASIGNATURAS; j++) {
                            printf("  %s: %.2f\n", asignaturas[j], calificaciones[i][j]);
                        }
                        printf("  Promedio: %.2f\n", promedioEstudiante[i]);
                        printf("  Nota más alta: %.2f\n", maxEstudiante[i]);
                        printf("  Nota más baja: %.2f\n", minEstudiante[i]);
                    }

                    printf("\n===== REPORTE POR ASIGNATURA =====\n");
                    for (int j = 0; j < ASIGNATURAS; j++) {
                        printf("\nAsignatura: %s\n", asignaturas[j]);
                        printf("  Promedio: %.2f\n", promedioAsignatura[j]);
                        printf("  Nota más alta: %.2f\n", maxAsignatura[j]);
                        printf("  Nota más baja: %.2f\n", minAsignatura[j]);
                        printf("  Aprobados: %d\n", aprobados[j]);
                        printf("  Reprobados: %d\n", reprobados[j]);
                    }
                    break;
                }

                case 4:
                    printf("\nSaliendo del programa. ¡Hasta luego!\n");
                    break;

                default:
                    printf("Opción inválida. Intenta de nuevo.\n");
            }

        } while (opcion!=4);

}