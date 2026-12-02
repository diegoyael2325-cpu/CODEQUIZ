
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define NIVELES 10
#define VIDAS 3

typedef struct {
    char *titulo;
    char *pregunta;
    char *opciones[4];
    char correcta;
    char *explicacion;
} Nivel;

Nivel juego[NIVELES] = {
    {"PRIMEROS PASOS",
     "Que funcion muestra texto en pantalla?",
     {"a) scanf()", "b) printf()", "c) main()", "d) return"},
     'b', "printf() muestra informacion en pantalla."},

    {"VARIABLES",
     "Que tipo de dato almacena numeros enteros?",
     {"a) int", "b) char", "c) float", "d) void"},
     'a', "int almacena numeros enteros."},

    {"ENTRADA DE DATOS",
     "Que funcion permite leer datos del usuario?",
     {"a) puts()", "b) printf()", "c) scanf()", "d) break"},
     'c', "scanf() permite recibir datos del usuario."},

    {"OPERADORES",
     "Que operador compara si dos valores son iguales?",
     {"a) =", "b) !=", "c) >=", "d) =="},
     'd', "El operador == compara dos valores."},

    {"CONDICIONALES",
     "Que estructura permite evaluar una condicion?",
     {"a) for", "b) if", "c) printf", "d) include"},
     'b', "if permite ejecutar instrucciones dependiendo de una condicion."},

    {"CICLOS",
     "Que ciclo se utiliza para repetir instrucciones?",
     {"a) if", "b) switch", "c) for", "d) return"},
     'c', "for permite repetir instrucciones."},

    {"CICLO WHILE",
     "Cuando termina un ciclo while?",
     {"a) Cuando la condicion es falsa",
      "b) Despues de una vuelta",
      "c) Cuando encuentra printf()",
      "d) Nunca termina"},
     'a', "while repite instrucciones mientras la condicion sea verdadera."},

    {"ARREGLOS",
     "Como se accede al primer elemento de un arreglo datos?",
     {"a) datos[1]", "b) datos(0)", "c) datos{0}", "d) datos[0]"},
     'd', "Los arreglos comienzan desde el indice 0."},

    {"FUNCIONES",
     "Que palabra permite devolver un valor desde una funcion?",
     {"a) continue", "b) return", "c) break", "d) printf"},
     'b', "return devuelve un valor desde una funcion."},

    {"RETO FINAL",
     "Que biblioteca permite utilizar printf() y scanf()?",
     {"a) stdio.h", "b) math.h", "c) string.h", "d) time.h"},
     'a', "stdio.h contiene funciones de entrada y salida."}
};

void limpiarPantalla() {
#ifdef _WIN32
    system("cls");
#else
    system("clear");
#endif
}

void encabezado(int nivel, int vidas, int estrellas) {
    printf("\n");
    printf("====================================================\n");
    printf("                    CODEQUIZ\n");
    printf("====================================================\n");
    printf(" NIVEL: %d/%d       VIDAS: %d/3\n",
           nivel, NIVELES, vidas);

    printf(" ESTRELLAS: ");
    for (int i = 0; i < estrellas; i++)
        printf("* ");

    printf("\n====================================================\n\n");
}

int esSalir(char texto[]) {
    int i;

    for (i = 0; texto[i]; i++)
        texto[i] = (char)tolower((unsigned char)texto[i]);

    texto[strcspn(texto, "\n")] = '\0';

    return strcmp(texto, "salir") == 0;
}

void bienvenida() {
    char entrada[100];

    limpiarPantalla();

    printf("\n");
    printf("   ____ ___  ____  _____  ____  _   _ ___ ____\n");
    printf("  / ___/ _ \\|  _ \\| ____|/ ___|| | | |_ _|  _ \\\n");
    printf(" | |  | | | | | | |  _|  \\___ \\| | | || || |_) |\n");
    printf(" | |__| |_| | |_| | |___  ___) | |_| || ||  __/\n");
    printf("  \\____\\___/|____/|_____| |____/ \\___/|___|_|\n");

    printf("\n       ¡BIENVENIDO A CODEQUIZ!\n");
    printf("     Aprende los fundamentos del lenguaje C\n\n");
    printf("       10 NIVELES | 3 VIDAS | 10 ESTRELLAS\n");
    printf("\n Escribe SALIR para cerrar el juego.\n");
    printf("\n Presiona ENTER para iniciar...");

    fgets(entrada, sizeof(entrada), stdin);

    if (esSalir(entrada))
        exit(0);
}

int main() {
    int vidas = VIDAS;
    int estrellas = 0;
    int nivel = 0;
    char respuesta[100];

    bienvenida();

    while (nivel < NIVELES) {

        limpiarPantalla();

        encabezado(nivel + 1, vidas, estrellas);

        printf(" NIVEL %d: %s\n\n",
               nivel + 1, juego[nivel].titulo);

        printf(" %s\n\n", juego[nivel].pregunta);

        for (int i = 0; i < 4; i++)
            printf(" %s\n", juego[nivel].opciones[i]);

        printf("\n----------------------------------------------------\n");
        printf(" Tu respuesta (a, b, c, d) o SALIR: ");

        if (fgets(respuesta, sizeof(respuesta), stdin) == NULL)
            break;

        if (esSalir(respuesta)) {
            printf("\nGracias por jugar CODEQUIZ.\n");
            return 0;
        }

        char opcion = '\0';

        for (int i = 0; respuesta[i]; i++) {
            if (!isspace((unsigned char)respuesta[i])) {
                opcion = (char)tolower((unsigned char)respuesta[i]);
                break;
            }
        }

        if (opcion == juego[nivel].correcta) {

            estrellas++;

            printf("\n ¡RESPUESTA CORRECTA!\n");
            printf(" ¡Has ganado una estrella!\n\n");
            printf(" APRENDIZAJE: %s\n",
                   juego[nivel].explicacion);

            printf("\n Presiona ENTER para continuar...");
            fgets(respuesta, sizeof(respuesta), stdin);

            nivel++;

        } else {

            vidas--;

            if (estrellas > 0)
                estrellas--;

            printf("\n ¡RESPUESTA INCORRECTA!\n");
            printf(" Has perdido una vida y una estrella.\n");
            printf(" Vidas restantes: %d\n", vidas);

            if (vidas == 0) {

                printf("\n");
                printf("====================================================\n");
                printf("                  ¡GAME OVER!\n");
                printf("====================================================\n");
                printf("\n Te has quedado sin vidas.\n");
                printf(" El juego comenzara desde el nivel 1.\n");

                printf("\n Presiona ENTER para reiniciar...");
                fgets(respuesta, sizeof(respuesta), stdin);

                vidas = VIDAS;
                estrellas = 0;
                nivel = 0;

            } else {

                printf("\n Intentalo nuevamente.");
                printf("\n Presiona ENTER para continuar...");
                fgets(respuesta, sizeof(respuesta), stdin);
            }
        }
    }

    limpiarPantalla();

    encabezado(NIVELES, vidas, estrellas);

    printf("\n");
    printf("****************************************************\n");
    printf(" ¡FELICIDADES, APRENDISTE LOS FUNDAMENTOS DE C!\n");
    printf(" Has completado los 10 niveles.\n");
    printf(" Estrellas obtenidas: %d/%d\n", estrellas, NIVELES);
    printf("****************************************************\n");

    printf("\n ¡Gracias por jugar CODEQUIZ!\n");
    printf(" Presiona ENTER para salir...");
    fgets(respuesta, sizeof(respuesta), stdin);

    return 0;
}

